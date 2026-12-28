#pragma once
#include <mdns.h>
extern "C" int os_endpoint(const uint8_t*,size_t);
namespace connectApi {
bool handles(const String& op){
 return op=="discover"||op=="probe"||op=="pair"||op=="testConnect"||op=="forgetConnect"||op=="remember";
}
int kind(const String& h){return os_endpoint((const uint8_t*)h.c_str(),h.length());}
bool valid(const String& p){return p=="openclaw"||p=="hermes";}
bool nearby(const String& h){
 IPAddress ip;
 if(!ip.fromString(h)||ip==WiFi.localIP()||kind(h)!=1)return false;
 uint32_t mask=WiFi.subnetMask();
 return mask&&(uint32_t(ip)&mask)==(uint32_t(WiFi.localIP())&mask);
}
bool saved(JsonObject obj){
 if(!nv.isKey("connect-v1"))return false;
 JsonDocument temp;
 if(deserializeJson(temp,nv.getString("connect-v1","")))return false;
 return obj.set(temp.as<JsonObjectConst>());
}
JsonDocument startupServers;
uint32_t scannedAt=0;
void discover(JsonArray rows){
 connectFound=-1;
 const bool temporary=!panelName::active;
 if(temporary&&mdns_init()!=ESP_OK)return;
 mdns_result_t* list=nullptr;
 mdns_query_ptr("_amiconnect","_tcp",3500,6,&list);
 for(auto r=list;r&&rows.size()<6;r=r->next){
   String p;
   for(size_t i=0;i<r->txt_count;i++)if(r->txt[i].key&&r->txt[i].value&&!strcmp(r->txt[i].key,"provider"))p=r->txt[i].value;
   if(!valid(p)||!r->port)continue;
   for(auto ip=r->addr;ip;ip=ip->next){
     if(ip->addr.type!=ESP_IPADDR_TYPE_V4)continue;
     String h=IPAddress(ip->addr.u_addr.ip4.addr).toString();
     if(!nearby(h))continue;
     auto o=rows.add<JsonObject>();o["provider"]=p;o["host"]=h;o["port"]=r->port;break;
   }
 }
 if(list)mdns_query_results_free(list);
 if(temporary)mdns_free();
 connectFound=rows.size();
}
struct Challenge{String host,provider,fp;uint16_t port;uint32_t created;};
Challenge ticket;
bool post(WiFiClientSecure& tls,const agents::Target& t,const String& body,JsonDocument& response){
 String head=String("POST /ami/")+(body.length()?"connect":"test")+" HTTP/1.1\r\nHost: "+t.host+":"+String(t.port)+"\r\nConnection: close\r\nContent-Type: application/json\r\nContent-Length: "+String(body.length())+"\r\n";
 if(t.token.length())head+="Authorization: Bearer "+t.token+"\r\n";
 head+="\r\n"+body;
 if(tls.print(head)!=head.length())return false;
 tls.setTimeout(6);
 uint32_t start=millis();
 String line;
 unsigned total=0;
 int length=-1;
 bool status=false;
 while(total<4096&&millis()-start<10000){
   int c=tls.read();
   if(c<0){if(!tls.connected())return false;delay(3);continue;}
   ++total;
   if(c=='\r')continue;
   if(c!='\n'){if(!c||line.length()>512)return false;line+=char(c);continue;}
   if(!status){if(!line.startsWith("HTTP/1.1 200 "))return false;status=true;}
   else if(!line.length()){
     if(length<1||length>768)return false;
     char buf[769];
     return tls.readBytes(buf,length)==size_t(length)&&!deserializeJson(response,(const char*)buf,length,DeserializationOption::NestingLimit(2));
   }else{
     line.toLowerCase();
     if(line.startsWith("content-length:"))length=line.substring(15).toInt();
     if(line.startsWith("transfer-encoding:"))return false;
   }
   line="";
 }
 return false;
}
int execute(JsonDocument& q,JsonDocument& reply,bool physical){
 String op=q["op"]|"",p=q["provider"]|"";
 reply["ok"]=true;
 auto data=reply["data"].to<JsonObject>();
 data["ok"]=true;
 auto fail=[&](const char* msg,int rc=-3){reply["ok"]=false;reply["error"]=msg;return rc;};
 if(physical&&op=="saved")return saved(data)?1:fail("Kayıtlı adres yok.",-1);
 if(op=="discover"){
   if(physical&&startupServers.size()&&millis()-scannedAt<30000)data["servers"].set(startupServers.as<JsonArrayConst>());
   else discover(data["servers"].to<JsonArray>());
   startupServers.clear();
   return 1;
 }
 if(physical&&op=="activeTest"){p=agents::selected;op="testConnect";}
 if(!valid(p))return fail("Önce bir asistan eşleştirin.",-2);
 bool test=op=="testConnect";
 agents::Target t;
 if(test||op=="forgetConnect"){
   t=p=="openclaw"?agents::claw:agents::hermes;
   if(!t.paired||!t.configured())return fail("Bu asistan eşleştirilmedi.",-2);
   if(!test)return agents::bindProfile(p,agents::Target{})?1:fail("Profil silinemedi.");
 }else{
   t.host=q["host"]|"";t.path="/ami";
   if(!q["port"].is<uint16_t>()||!(t.port=q["port"].as<uint16_t>()))return fail("Geçersiz port.");
 }
 int type=kind(t.host);
 if(!type||(type==1&&!nearby(t.host)))return fail("Yerel ağ adresini veya HTTPS alan adını kontrol edin.");
 if(op=="remember"){
   if(type!=2)return fail("Uzak sunucu için bir alan adı gerekli.");
   JsonDocument clean;clean["host"]=t.host;clean["port"]=t.port;clean["provider"]=p;
   String enc;serializeJson(clean,enc);
   return !clean.overflowed()&&enc.length()&&nv.putString("connect-v1",enc)==enc.length()?1:fail("Adres kaydedilemedi.");
 }
 String expected=t.pin,body;
 if(op=="pair"){
   String code=q["code"]|"";
   if(ticket.fp.length()!=64||ticket.host!=t.host||ticket.port!=t.port||ticket.provider!=p||
      ticket.fp.substring(0,12)!=(q["fingerprint"]|"")||millis()-ticket.created>=300000||
      code.length()!=4||strspn(code.c_str(),"0123456789")!=4)return fail("Sunucuyu yeniden seçin ve dört rakam girin.");
   expected=ticket.fp;
   body="{\"provider\":\""+p+"\",\"code\":\""+code+"\"}";
 }else if(!test&&op!="probe")return fail("Geçersiz işlem.");
 WiFiClientSecure tls;
 if(type==1)tls.setInsecure();else tls.setCACertBundle(publicRoots);
 tls.setHandshakeTimeout(9);
 if(!tls.connect(t.host.c_str(),t.port,9000))return fail("Sunucuya bağlanılamadı. Adresi ve sertifikayı kontrol edin.");
 String fp=trust::fingerprint(tls);
 if(fp.length()!=64)return fail("Sertifika okunamadı.");
 if(op=="probe"){
    ticket={t.host,p,fp,t.port,millis()};
    data["fingerprint"]=fp.substring(0,12);data["local"]=type==1;return 1;
 }
 // Never write credentials before matching the entire previously approved leaf.
 if((type==1||!test)&&fp!=expected)return fail("Sunucu kimliği değişti. Eşleştirmeyi yeniden başlatın.");
 JsonDocument response;
 if(!post(tls,t,body,response)||p!=(response["provider"]|""))return fail(test?"Bağlantı doğrulanamadı.":"Kod veya bağlantı geçersiz. Süre dolduysa yeni kod alın.");
 if(test)return response["ok"]==true?1:fail("Sunucu hazır değil.");
 ticket=Challenge{};
 t.token=response["token"]|"";
 if(t.token.length()<32||t.token.length()>256||strspn(t.token.c_str(),"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_")!=t.token.length())return fail("Geçersiz cihaz anahtarı.");
 if(type==1)t.pin=fp;
 t.paired=true;
 return agents::bindProfile(p,t)?1:fail("Profil kaydedilemedi.");
}
}
extern "C" int ami_bridge(const uint8_t* src,size_t n,uint8_t* out,size_t cap){
 JsonDocument q,d;
 if(deserializeJson(q,src,n))return -3;
 int rc=connectApi::execute(q,d,true);
 if(rc<0)return rc;
 if(d.overflowed()||measureJson(d["data"])>=cap)return -3;
 return serializeJson(d["data"],out,cap);
}
extern "C" int ami_modal_key(){
 uint32_t start=millis();
 while(millis()-start<120000){
   M5Cardputer.update();speakLevel();
   int k=readKey();
   if(k>0&&k<256){
     bool accepted=presses.accept(k,doublePress);
     if((!accepted||!doublePress)&&speaking&&k>='0'&&k<='9'){
       clearSpeech();auto clip=prompt::key(26+k-'0');speaker.playRaw(clip.data,clip.length,english?prompt::rate:11025,false,1,1,true);
     }else if(!accepted)preview(k);
     if(accepted)return k;
   }
   delay(3);
 }
 return 0;
}
