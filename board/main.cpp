#include <M5Cardputer.h>
#include <ArduinoJson.h>
#include <WiFiClientSecure.h>
#include <WiFi.h>
#include <Preferences.h>
#include <SPI.h>
#include <esp_bt.h>
#include <esp_https_server.h>
#include "openai_roots.h"
static bool english=false,languageChosen=false;
#include "prompts.h"
#include "voice.h"
#include "wizard_speech.h"
#include "keys.h"
#include "press.h"
#include "level.h"
#include "melody.h"
#include "chimes.h"
#include <esp_sleep.h>
#include <driver/rtc_io.h>
#include <atomic>
#include <memory>
SET_LOOP_TASK_STACK_SIZE(24576);
static Preferences nv;
constexpr char osName[]="AccessiMind OS";
constexpr char osVersion[]="0.6.0-dev";
static uint8_t volume=200;
extern "C" {
int os_path(const uint8_t*,size_t);
struct CtrlExit { uint32_t first,count,down; }; // Rust keys::CtrlExit
int os_ctrl_exit(CtrlExit*,uint32_t,uint32_t,uint32_t);
uint32_t ami_hid_pending();
bool ami_hid_reply(uint32_t,bool);
uint32_t ami_hid_events();
unsigned ami_hid_link();
int os_radio(uint32_t,const uint8_t*,size_t,uint8_t*,size_t);
int os_files(uint32_t,const uint8_t*,size_t,uint8_t*,size_t);
int os_action(const uint8_t*,size_t,uint8_t*,size_t,uint8_t*);
void ami_audio_stop();
void os_run();
}
bool performAction(const String&,JsonDocument&);
void appendState(JsonDocument&);
esp_err_t transferFile(httpd_req_t*);
std::atomic<bool> transferBusy(false);
#include "manager.h"
using manager::cfg;
#include "io_base.h"
#include "personal.h"
static bool speaking=true,verbose=false,contrast=false,router=false,doublePress=true;
static int connectFound=-1;
extern "C" uint8_t ami_language(){return languageChosen?(english?2:1):0;}
static const char* languageCode(){return english?"en":"tr";}
static bool setLanguage(JsonVariantConst v);
#include "wizard.h"
static uint32_t homeReturns=0;
#include "serial_api.h"
static void clearSpeech();
enum PhysicalKey { PHYSICAL_VOICE=257, PHYSICAL_FUNCTION, PHYSICAL_SHIFT, PHYSICAL_CTRL, PHYSICAL_OPTION, PHYSICAL_ALT };
static int readKey(){
 auto& kb=M5Cardputer.Keyboard;
 static bool held=false;
 bool changed=kb.isChange();
 if(!kb.isPressed())held=false;
 if(M5Cardputer.BtnA.wasPressed())return PHYSICAL_VOICE;
 if(!kb.isPressed()||held)return 0;
 auto& k=kb.keysState();
 held=true;
 if(k.del)return 8;
 if(k.enter)return 13;
 if(k.tab)return 9;
 if(k.space)return ' ';
 if(!k.word.empty())return uint8_t(k.word.back());
 // A modifier alone may subsequently become a chord.
 held=false;
 if(!changed)return 0;
 return k.fn?PHYSICAL_FUNCTION:k.shift?PHYSICAL_SHIFT:k.ctrl?PHYSICAL_CTRL:k.opt?PHYSICAL_OPTION:k.alt?PHYSICAL_ALT:0;
}
static void preview(int key){
 if(!speaking || capturing)return;
 clearSpeech();
 int label=0;
 switch(key){
 case PHYSICAL_VOICE:addWord(prompt::topKey());break;
 case 13:addWord(prompt::enterKey());break;
 case 8:addWord(prompt::deleteKey());break;
 case ' ':addWord(prompt::spaceKey());break;
 case '+':case '=':addWord(prompt::plusKey());break;
 case '-':addWord(prompt::minusKey());break;
 case '0':case 'p':case 'P':label=123;break;
 case '9':label=15;break;
 case 'w':case 'W':label=45;break;
 case 'h':case 'H':label=81;break;
 case 9:label=117;break;
 case PHYSICAL_FUNCTION:case PHYSICAL_SHIFT:case PHYSICAL_CTRL:case PHYSICAL_OPTION:case PHYSICAL_ALT:label=118+key-PHYSICAL_FUNCTION;break;
 default:{
   const char* symbols="abcdefghijklmnopqrstuvwxyz0123456789`~!@#$%^&*()_[]{}\\|;:'\",.<>/?";
   auto pos=strchr(symbols,tolower(uint8_t(key)));
   if(pos&&*pos){auto clip=prompt::key(pos-symbols);speaker.playRaw(clip.data,clip.length,english?prompt::rate:11025,false,1,1,true);}
   return;
 }
 }
 if(label)phrase[wordCount++]=prompt::menu(label);
 speakLevel();
}
#include "pairing.h"
void poll(){
 M5Cardputer.update();
 int key=readKey();
 if(!key)return;
 bool recording=!strcmp(state,"recording");
 if(!presses.accept(key,doublePress)){
   if(recording&&capturing&&(key==8||key==13||key==PHYSICAL_VOICE)){
     // Do not feed the prompt into the user's recording.
     pauseMic();
     if(speaking){clearSpeech();phrase[wordCount++]=prompt::menu(key==8?125:124);speakLevel();}
   }else if(!capturing)preview(key);
   return;
 }
 if(key==8)cancelled=true;
 if((key==PHYSICAL_VOICE||key==13)&&recording)sendRequested=true;
}
#include "trust.h"
#include "voice_io.h"
#include "transfer.h"
#include "mode_switch.h"
static ModeSwitch pendingMode;
static uint32_t cloudAt=0;
static String cloudBody,jobId,cloudReply;
RTC_NOINIT_ATTR uint32_t keyboardBoot;
constexpr uint32_t keyboardMagic=0x414d494b;
static IPAddress addressNow(){return WiFi.localIP();}
extern "C" void ami_draw(const uint8_t* p,size_t n){
 auto& d=M5Cardputer.Display;
 d.fillScreen(contrast?0:0x0841);d.setTextSize(1);d.setCursor(3,3);
 d.setTextColor(contrast?0xffff:0x07ff);
 int y=3;
 for(size_t i=0;i<n&&y<112;i++){
   if(p[i]=='\n'){y+=12;d.setCursor(3,y);d.setTextColor(0xffff);}
   else{if(p[i]=='>')d.setTextColor(0xffe0);d.write(p[i]);}
 }
 d.setCursor(3,113);d.printf("%d%% %s %s  v%s",M5.Power.getBatteryLevel(),online?"WiFi":"-",agents::name(),osVersion);
 d.setCursor(3,124);d.printf("%s %s  0 PIN","HTTPS",addressNow().toString().c_str());
}

static void clearSpeech(){
 speaker.stop(1);letterStart=letterEnd=nextWord=wordCount=0;
}
static void speakDigits(String s){
 for(char c:s){
   if(c>='0'&&c<='9')phrase[wordCount++]=prompt::number(c-'0');
   if(c=='.')addWord(prompt::dot());else addWord(digitGap);
 }
}
extern "C" void ami_say(uint32_t id,uint32_t number,const uint8_t* p,size_t len){
 clearSpeech();
 if(id&0x100){
    wizardSpeech(id,number,doublePress,[](prompt::Word w){addWord(w);});
    speakLevel();return;
 }
 if(id==168)++homeReturns;
 if(!speaking)return;
 if(id==146){
    addWord(prompt::tr::menu(146));addWord(prompt::en::menu(146));
    if(doublePress){addWord(prompt::tr::menu(115));addWord(prompt::en::menu(115));}
    speakLevel();return;
 }
 if(id==147||id==148){
    addWord(id==147?prompt::en::menu(147):prompt::tr::menu(148));
    speakLevel();return;
 }
 // Queue the selected item after the return announcement without interrupting it.
 if(id==168&&number>0&&number<=8){
    addWord(prompt::menu(168));
    id=number;
 }
 if(number>0&&number<=8)addNumber(number);
 phrase[wordCount++]=prompt::menu(id);
 letterStart=wordCount;
 for(size_t i=0;i<len&&wordCount<40;i++){
  const char* alphabet="abcdefghijklmnopqrstuvwxyz0123456789";
  char c=tolower(p[i]);
  const char* a=c?strchr(alphabet,c):nullptr;
  if(a){auto k=prompt::key(a-alphabet);phrase[wordCount++]={k.data,k.length};}
 }
 letterEnd=wordCount;
 if(id==145&&!cfg.ssid.length())addWord(prompt::menu(107));
 if(id==130)phrase[wordCount++]=prompt::menu(131);
 if((id==42||id==43)&&number&&len)phrase[wordCount++]=prompt::menu(129);
 if(id==80||id==91)phrase[wordCount++]=prompt::menu(doublePress?115:116);
 if(id==164){
    addWord(prompt::menu(!english&&turkishShift?96:97));
    if(english)addWord(prompt::menu(167));
 }
 if(id==106||id==145)addWord(prompt::menu(english?167:turkishShift?165:166));
 if(id==59)phrase[wordCount++]=prompt::menu(doublePress?96:97);
 if(id==80&&!cfg.ssid.length())phrase[wordCount++]=prompt::menu(107);
 if((verbose&&id<=72)||(!number&&(id==53||id==58)))phrase[wordCount++]=prompt::menu(82);
 speakLevel();
}
static void say(unsigned id){ami_say(id,0,nullptr,0);}
static bool saveLanguage(bool en){
 if(!savePrefs(true,en,setupComplete,doublePress,speaking)){say(126);return false;}
 say(145);return true;
}
static bool setLanguage(JsonVariantConst v){
 JsonString s=v.as<JsonString>();
 if(!s||s.size()!=2)return false;
 if(!strcmp(s.c_str(),"tr"))return saveLanguage(false);
 if(!strcmp(s.c_str(),"en"))return saveLanguage(true);
 return false;
}
#include "connect.h"
void appendState(JsonDocument& d){
 d["turkishShift"]=turkishShift;d["inputLayout"]=english?"us":"tr-Q";d["setupComplete"]=setupComplete;d["language"]=languageCode();d["languageChosen"]=languageChosen;
 connectApi::saved(d["connect"].to<JsonObject>());
 d["doublePress"]=doublePress;d["speaking"]=speaking;d["verbose"]=verbose;d["contrast"]=contrast;d["router"]=router;d["ble"]=false;
 d["volume"]=level::percent(volume);
}
static bool dispatch(const String& body,JsonDocument& d){
 if(transferBusy.exchange(true)){d["error"]="Cihaz meşgul";return false;}
 uint8_t json=0;
 int n=os_action((const uint8_t*)body.c_str(),body.length(),encoded,8192,&json);
 encoded[abs(n)]=0;
 String result((char*)encoded,abs(n));memset(encoded,0,8193);transferBusy=false;
 d["ok"]=n>=0;
 if(n<0)d["error"]=result;
 else if(json)d["data"]=serialized(result);
 else d["data"]=result;
 return n>=0;
}
bool performAction(const String& body,JsonDocument& d){
 JsonDocument req;
 if(deserializeJson(req,body,DeserializationOption::NestingLimit(3)))return false;
 String op=req["op"]|"";
 if(op=="input"){
    JsonString lang=req["language"].as<JsonString>();
    bool valid=lang&&lang.size()==2&&(!strcmp(lang.c_str(),"tr")||!strcmp(lang.c_str(),"en"))&&req["turkishShift"].is<bool>();
    bool ok=valid&&savePrefs(true,!strcmp(lang.c_str(),"en"),setupComplete,doublePress,speaking,req["turkishShift"].as<bool>());
    d["ok"]=ok;
    if(ok){d["data"]["language"]=languageCode();d["data"]["turkishShift"]=turkishShift;say(145);}
    else d["error"]=english?"Unable to save input settings.":"Giriş ayarları kaydedilemedi.";
    return ok;
 }
 if(op=="wizard"){
    bool ok=wizardRequest(req);
    d["ok"]=ok;
    if(ok)d["data"]["setupComplete"]=true;
    else d["error"]=english?"Setup could not be saved.":"Kurulum kaydedilemedi.";
    return ok;
 }
 if(op=="language"){
    bool ok=setLanguage(req["language"]);
    d["ok"]=ok;
    if(ok)d["data"]["language"]=languageCode();
    else d["error"]=english?"Unable to save language.":"Dil kaydedilemedi.";
    return ok;
 }
 if(op=="cloudResult"){
   if(!jobId.length()||jobId!=req["job"].as<String>())return false;
   if(!cloudAt)return !deserializeJson(d,cloudReply);
 }else if(op=="cloud"||op=="cloudGet"||connectApi::handles(op)){
   if(cloudAt||!WiFi.isConnected()){d["error"]="Ağ hazır değil veya aktarım sürüyor.";return false;}
   jobId=String(esp_random(),HEX)+String(esp_random(),HEX);
   cloudBody=body;cloudReply="";cloudAt=millis()+700;
 }else return dispatch(body,d);
 d["ok"]=true;d["pending"]=true;d["job"]=jobId;
 return true;
}

extern "C" int ami_command(uint32_t cmd,uint32_t arg){
 clearSpeech();
 switch(cmd){
 case 164:
   if(english){say(167);break;}
   if(!savePrefs(true,false,setupComplete,doublePress,speaking,!turkishShift)){say(126);return -1;}
   say(164);break;
 case 154:return savePrefs(true,arg&2,true,arg&4,arg&8)?0:-1;
 case 153:return (arg==1||arg==2)&&saveLanguage(arg==2)?0:-1;
 case 150:
   if(!WiFi.isConnected()||!uint32_t(WiFi.localIP()))return -2;
   if(cloudAt||pendingMode.mode||transferBusy.exchange(true))return -1;
   ami_audio_stop();manager::unpublish();presses.resetPair();break;
 case 151:presses.resetPair();transferBusy=false;manager::dirty=true;break;
 case 11:case 52:
   if(speaking){phrase[wordCount++]=prompt::menu(cmd);addNumber(cmd==11?constrain(M5.Power.getBatteryLevel(),0,100):level::percent(volume));}break;
 case 12:say(online?96:97);break;
 case 13:say(!agents::remote()?41:agents::selected=="openclaw"?42:43);break;
 case 14:say(94);if(speaking){phrase[wordCount++]=prompt::menu(101);speakDigits(String(ESP.getFreeHeap()/1024));}break;
 case 15:if(!manager::handle)say(97);else speakDigits(addressNow().toString());break;
 case 33:say(89);break;
 case 41:case 42:case 43:
   say((cmd!=41||cfg.key.length())&&agents::choose(cmd==41?"openai":cmd==42?"openclaw":"hermes")?cmd:108);break;
 case 44:case 45:
   if(transferBusy.exchange(true))return -1;
   ami_audio_stop();delay(40);startRequested=true;webOnce=cmd==45;voiceRequest();startRequested=false;webOnce=false;presses.resetPair();transferBusy=false;manager::dirty=true;break;
 case 53:case 58:
   pendingMode.request(cmd,millis());break;
 case 57:{uint8_t buf[40];if(os_radio(7,nullptr,0,buf,sizeof buf)>=0){router=false;say(97);}else say(87);break;}
 case 90:addWord(prompt::panelCode());speakDigits(manager::hearCode());break;
 case 101:router=arg;break;
 case 96:case 97:case 114:case 55:case 56:case 59:case 100:{
   int pct=level::percent(volume);
   if(cmd==96||cmd==97)pct=level::step(pct,cmd==96);
   bool speak=speaking,detail=verbose,high=contrast,twice=doublePress;
   if(cmd==114)speak=!speak;
   if(cmd==55)detail=!detail;
   if(cmd==56)high=!high;
   if(cmd==59)twice=!twice;
   if(cmd==100){
     pct=arg&255;speak=arg&256;detail=arg&512;high=arg&1024;
     if(arg&4096)twice=!(arg&2048);
   }
   const uint32_t ui=prefFlags(languageChosen,english,setupComplete)|pct|(speak<<8)|(detail<<9)|(high<<10)|(!twice<<11);
   if(nv.putUInt("ui",ui)!=sizeof(ui)){say(126);return -1;}
   presses.resetPair();
   ++setupRevision;doublePress=twice;speaking=speak;verbose=detail;contrast=high;
   volume=level::raw(pct);speaker.setVolume(volume);
   manager::dirty=true;
   if(cmd==96||cmd==97)addNumber(pct);
   else if(cmd==114&&!speaking)phrase[wordCount++]=prompt::menu(97);
   else if(cmd==59)say(doublePress?115:116);
   else say(cmd==100?88:(cmd==114?speaking:cmd==55?verbose:contrast)?96:97);
   break;}
 default:return -1;
 }
 return 0;
}

extern "C" uint32_t ami_tick(){
 delay(3);M5Cardputer.update();speakLevel();usb=Serial.isPlugged();
 static bool discard=false;
 for(int i=0;i<512&&Serial.available();i++){
  char c=Serial.read();
  if(c=='\n'){if(!discard&&input.length())serialCommand();input="";discard=false;}
  else if(c!='\r'&&!discard){if(input.length()>=8192||!input.concat(c))discard=true;}
 }
 if(usbSetup::active){usbSetup::tick();return 0;}
 if(manager::code.load()>=0&&manager::expired())manager::code.store(-1);
 manager::service();
 if(pendingMode.mode){
   // Read cancellation before testing the deadline, even on the last tick.
   int key=readKey();
   auto mode=pendingMode.poll(key,millis());
   if(mode){
     if(mode==53)keyboardBoot=keyboardMagic;else pairing::boot=pairing::magic;
     ESP.restart();
   }
   if(pendingMode.mode||!key)return 0;
   if(!presses.accept(key,doublePress)){preview(key);return 0;}
   return key;
 }
 if(cloudAt&&int32_t(millis()-cloudAt)>=0){
  manager::unpublish();JsonDocument reply,request;
  if(!deserializeJson(request,cloudBody)&&connectApi::handles(request["op"]|""))connectApi::execute(request,reply,false);
  else dispatch(cloudBody,reply);
  manager::dirty=true;
  memset(cloudBody.begin(),0,cloudBody.length());cloudBody="";serializeJson(reply,cloudReply);cloudAt=0;
 }
 if(manager::reconnect&&int32_t(millis()-manager::reconnect)>=0){
   manager::reconnect=0;manager::unpublish();join();
 }
 bool connected=WiFi.isConnected()&&uint32_t(WiFi.localIP());
 if(connected!=online){
   online=connected;manager::dirty=true;
   connectFound=-1;connectApi::startupServers.clear();
   if(online&&!agents::claw.configured()&&!agents::hermes.configured()&&!cfg.key.length()&&!manager::handle){
      connectApi::discover(connectApi::startupServers.to<JsonArray>());
      connectApi::scannedAt=millis();
   }
   if(online)configTime(0,0,"pool.ntp.org","time.google.com");
   else manager::unpublish();
 }
 static uint32_t retry=0;
 if(online&&(!manager::handle||identity::ip!=WiFi.localIP().toString())&&int32_t(millis()-retry)>=0){
  manager::publish(WiFi.localIP());retry=millis()+3000;return 256;
 }
 if(manager::dirty){manager::dirty=false;return 256;}
 int key=readKey();
 if(!key)return 0;
 bool digit=key>='1'&&key<='8';
 if(!presses.accept(key,doublePress)){
   if(digit){
     // The file browser reserves 7 and 8 for paging. Let Rust preview them.
     return key|1024;
   }
   preview(key);return 0;
 }
 if(key==PHYSICAL_VOICE)return 257;
 if(key==8)ami_audio_stop();
 if(key>255||key==9){if(!doublePress)preview(key);return 0;}
 if(!doublePress&&key>=33&&key<=126&&!digit&&!strchr("09hHpPwW+=-",key))preview(key);
 return digit&&doublePress?(key|512):key;
}
static void leaveKeyboard(){
 clearSpeech();
 if(speaking){
   say(168);
   const uint32_t started=millis();
   while((nextWord<wordCount||speaker.isPlaying(1))&&millis()-started<3500){
     speakLevel();delay(5);
   }
   delay(110);
 }
 ESP.restart();
}
static void keyboardMode(){
 CtrlExit exitKeys{};
 uint8_t buf[16]={};
 int n=os_radio(4,nullptr,0,buf,16);
 if(n<0){play(prompt::errorTone());delay(2000);ESP.restart();}
 screen("hid",english?"BT Keyboard US":"BT Turkce Q");
 uint64_t heldKeys=0;
 uint32_t start=0;
 bool replay=true;
 int lastResult=1;
 unsigned lastLink=~0u;
 bool reporting=false;
 uint32_t compareId=0;
 uint32_t repeatAt=0;
 for(;;){
  delay(6);M5Cardputer.update();speakLevel();
  if(M5Cardputer.BtnA.wasPressed()){
   start=millis();
   if(presses.accept(PHYSICAL_VOICE,doublePress))replay=true;
   else preview(PHYSICAL_VOICE);
  }
  if(M5Cardputer.BtnA.isPressed()&&start&&millis()-start>2000)leaveKeyboard();
  if(!M5Cardputer.BtnA.isPressed())start=0;
  // Report state changes only. No keys, passkeys or device identifiers.
  unsigned link=ami_hid_link();
  if(Serial && (!reporting||link!=lastLink)){
    Serial.printf("HID link=%u\n",link);
    lastLink=link;lastResult=1;
  }
  reporting=bool(Serial);
  uint32_t notice=ami_hid_events();
  unsigned id=notice&255;
  if(notice&&Serial)Serial.printf("HID event=%u reason=%u\n",id,unsigned(notice>>8));
  if(id){
    presses.resetPair();
    compareId=id==175?ami_hid_pending():0;
  }
  if(id==172||id==175)repeatAt=millis()+12000;
  if(id==1||id==106||id==170||id==171)repeatAt=0;
  if(repeatAt&&int32_t(millis()-repeatAt)>=0){repeatAt=0;replay=true;}
  if(id==170||id==171){
    replay=false;
    say(id);
    if(speaking)addWord(prompt::menu(173));
  }else if(replay||id==172||id==175||id==106){
    n=os_radio(8,nullptr,0,buf,16);
    if(n==6){
      clearSpeech();
      addWord(prompt::btDigits());
      speakDigits(String((char*)buf,6));
      if(speaking)addWord(prompt::menu(compareId?175:172));
      speakLevel();
    }else if(n==9)say(106);
    else {
      say(173);
      if(speaking){
        addWord(prompt::menu(174));
        if(doublePress)addWord(prompt::menu(115));
      }
    }
    replay=false;
  }
  // Send only newly pressed physical keys. Releasing a modifier must
  // not resend a held letter. Modifier-only presses never send Escape.
  const auto& k=M5Cardputer.Keyboard.keysState();
  const bool other=M5Cardputer.BtnA.isPressed()||M5Cardputer.Keyboard.isPressed()>(k.ctrl?1:0);
  if(os_ctrl_exit(&exitKeys,k.ctrl,other,millis()))leaveKeyboard();
  uint64_t current=0;
  for(uint8_t key:k.hid_keys){
    if(key<4||key>56)continue;
    uint64_t bit=uint64_t(1)<<key;
    bool fresh=!((current|heldKeys)&bit);
    current|=bit;
    if(!fresh)continue;
    if(compareId&&(key==40||key==42)){
      bool yes=key==40;
      if(presses.accept(yes?13:8,doublePress)){
        if(!ami_hid_reply(compareId,yes))say(170);
        else clearSpeech();
        compareId=repeatAt=0;
      }else preview(yes?13:8);
      continue;
    }
    // The number row is ordinary keyboard input once connected.
    if(key==30&&os_radio(8,nullptr,0,buf,16)!=9){
      if(presses.accept('1',doublePress))replay=true;
      else preview('1');
      continue;
    }
    presses.resetPair();
    uint8_t data[]={key,uint8_t((k.ctrl?1:0)|(k.shift?2:0)|(k.alt?4:0)|(k.opt?8:0)),uint8_t(k.fn),uint8_t(!english&&turkishShift)};
    int result=os_radio(9,data,sizeof(data),nullptr,0);
    if(result!=lastResult){
      if(Serial)Serial.printf("HID delivery=%d\n",result);
      if(result<0&&speaking)play(prompt::errorTone());
      lastResult=result;
    }
  }
  heldKeys=current;
 }
}
void setup(){
 auto conf=M5.config();M5Cardputer.begin(conf,true);
 Serial.begin(115200);SPI.begin(40,39,14,12);
 nv.begin("accessimind",false);manager::load();agents::load();
 auto lang=nv.getUChar("language",0);
 english=lang==2;
 languageChosen=english||lang==1||cfg.ssid.length()||cfg.key.length()||agents::claw.configured()||agents::hermes.configured();
 unsigned ui=nv.getUInt("ui",78|256);
 if(ui&0x8000u){
    turkishShift=!(ui&0x10000u);languageChosen=ui&4096;english=ui&8192;setupComplete=ui&16384;
 }else{
    // A prior installation is ready to use. A fresh board resumes until saved.
    setupComplete=languageChosen;
    nv.putUInt("ui",ui|prefFlags(languageChosen,english,setupComplete));
 }
 speaking=ui&256;verbose=ui&512;contrast=ui&1024;doublePress=!(ui&2048);volume=level::raw(ui&255);
 memset(digitGap,128,sizeof digitGap);
 mic.end();speaker.begin();speaker.setVolume(volume);
 bool sw=esp_reset_reason()==ESP_RST_SW;
 bool pair=sw&&pairing::boot==pairing::magic,hid=sw&&keyboardBoot==keyboardMagic;
 pairing::boot=keyboardBoot=0;
 WiFi.persistent(false);
 WiFi.setHostname(panelName::host);
 if(hid)keyboardMode();
 if(pair){pairing::run();ESP.restart();}
 esp_bt_controller_mem_release(ESP_BT_MODE_BTDM);
 startupQueued=chime(chimes::startup);
 WiFi.mode(WIFI_STA);
 if(cfg.ssid.length())join();
}
void loop(){os_run();}
