#pragma once
unsigned capture(){
    screen("recording",english?"Listening":"Dinliyorum");
    play(prompt::listen());
    while(speaker.isPlaying(0)&&!cancelled){poll();delay(2);}
    if(cancelled)return 0;
    Codec codec;
    int peak=0;
    unsigned count=0;
    auto resume=[&](){
        speaker.end();
        capturing=mic.begin();
        if(capturing && !M5.In_I2C.writeRegister8(0x18,0x14,0x14,100000))event("Mikrofon kazancı ayarlanamadı.");
        return capturing&&mic.record(pcm[count%2],samples,16000)&&mic.record(pcm[(count+1)%2],samples,16000);
    };
    bool ok=true;
    uint32_t last=millis();
    while(ok&&!cancelled&&!sendRequested&&count<blocks){
        poll();
        if(!capturing){
            if(cancelled||sendRequested)break;
            if(speaker.isPlaying(1)||nextWord<wordCount||pending>=0){delay(2);continue;}
            ok=resume();
            last=millis();
            continue;
        }
        if(mic.isRecording()>1){
            if(millis()-last>1000)ok=false;
            delay(1);
            continue;
        }
        last=millis();
        auto buf=pcm[count%2];
        for(int i=0;i<samples;i+=2){
            peak=max(peak,abs((int)buf[i]));
            auto a=codec.encode(buf[i]);
            encoded[(count*samples+i)/2]=a|(codec.encode(buf[i+1])<<4);
        }
        ++count;
        ok=mic.record(buf,samples,16000);
    }
    if(capturing)mic.end();
    capturing=false;
    speaker.begin();speaker.setVolume(volume);
    event("Kayıt ms="+String(count*40)+" peak="+String(peak));
    if(ok&&!cancelled&&count)play(prompt::sent());
    return ok?count:0;
}

// Channel 0 carries speech, channel 1 key feedback, channel 2 the waiting loop.
struct WaitingMusic {
    bool active=false;
    void update(){
        if(cancelled||active||speaker.isPlaying(0)||speaker.isPlaying(1))return;
        active=speaker.playRaw(melody,sizeof(melody)/sizeof(*melody),melodyRate,false,20,2,true);
        if(active)event("Bekleme melodisi başladı.");
    }
    void stop(){
        if(!active)return;
        active=false;
        speaker.stop(2);
        event("Bekleme melodisi durdu.");
    }
    ~WaitingMusic(){stop();}
};
#include "direct.h"
#include "relay.h"

// Exercise the entire voice path with a built-in prompt, without microphone or personal context.
unsigned sampleTest(){
    Codec codec;
    const unsigned frames=std::min<unsigned>(blocks,prompt::listen().length*16000UL/prompt::rate/samples);
    for(unsigned i=0;i<frames*samples;i+=2){
        auto sample=[](unsigned j){return (int(prompt::listen().data[j*prompt::rate/16000])-128)*220;};
        auto lo=codec.encode(sample(i));
        encoded[i/2]=lo|(codec.encode(sample(i+1))<<4);
    }
    return frames;
}
void voiceRequest(){
    noVoice=false;
    cancelled=false;
    sendRequested=false;
    bool test=testRequested;testRequested=false;
    bool force=webOnce,probe=webTest;
    webOnce=webTest=false;
    bool rec=startRequested;
    startRequested=false;
    String text=utterance; utterance="";
    if(!cfg.ssid.length()||(!agents::remote()&&!cfg.key.length())){play(prompt::setupNeeded());return;}
    if(!WiFi.isConnected()){play(prompt::offline());return;}
    manager::unpublish();
    bool sleep=WiFi.getSleep();
    WiFi.setSleep(false);
    WaitingMusic music;
    bool ok=true;
    if(agents::remote()){
        const auto& t=agents::active();
        int http=0;
        unsigned frames=rec?capture():0;
        ok=!cancelled&&(!rec||frames)&&relay::run(t.host,t.port,t.path,t.token,text,frames,music,force,&http);
        music.stop();WiFi.setSleep(sleep);memset(encoded,0,sizeof encoded);
        if(cancelled)play(prompt::cancelled());
        else if(noVoice)play(prompt::noVoice());
        else if(force&&(http==404||http==405||http==501))play(prompt::menu(169));
        else if(force&&http==424)play(prompt::webFailed());
        else if(!ok)play(prompt::errorTone());
        ready();return;
    }
    if(rec){
        direct::Request upload(music);
        if(!test)upload.prepare(); // Only handshake. No audio is sent until recording ends.
        auto n=test?sampleTest():capture();
        screen("waiting","OpenAI");
        ok=n&&!cancelled&&direct::transcribe(cfg.key,n,text,upload);
    }
    String answer;
    String instructions=cfg.persona+(english?"\nUser preferences and notes:\n":"\nKullanıcı tercihleri ve notları:\n")+cfg.memory;
    JsonDocument example;
    if(test){
        instructions=longTest?"Sadece birden yirmiye kadar sırayla say.":"Sadece Test başarılı de.";
        if(longTest)deserializeJson(example,R"([{"q":"Merhaba","a":"Merhaba."}])");
    }
    JsonDocument evidence;
    bool webFailed=false;
    auto normalized=web::fold(text.c_str());
    auto past=manager::history.as<JsonArrayConst>();
    const char* last=past.size()?past[past.size()-1]["place"]|"":"";
    bool follow=!test&&!probe&&*last&&web::follow(normalized);
    bool forecast=web::weather(normalized)||follow;
    bool lookup=ok&&!cancelled&&!test&&web::wants(text.c_str(),force||follow);
    String place;
    if(lookup&&forecast){
        place=web::city(normalized);
        if(!place.length()&&*last&&strcmp(last,"?")&&(web::generic(normalized)||follow))place=last;
        if(!place.length()&&web::generic(normalized)){
            music.stop();memset(encoded,0,sizeof encoded);
            WiFi.setSleep(sleep);
            manager::remember(text,english?"Which city would you like the weather for?":"Hangi şehir için hava durumunu öğrenmek istiyorsunuz?");
            if(manager::history.size())manager::history[manager::history.size()-1]["place"]="?";
            ready();play(prompt::cityNeeded());return;
        }
        if(place=="?")place="";
    }
    if(lookup){
        String query=text;
        if(forecast){
            if(!english&&place.length())query=place+", Türkiye. Hava durumu. "+text;
            time_t now=time(nullptr)+10800;
            struct tm tr;
            char date[16];
            if(!english&&now>1700000000&&gmtime_r(&now,&tr)&&strftime(date,sizeof date,"%Y-%m-%d",&tr))
                query+=" (Türkiye'de bugün "+String(date)+")";
        }
        ok=direct::search(cfg.key,query,evidence,music,forecast);
        if(!ok&&!cancelled&&forecast&&direct::http==200)
            ok=direct::search(cfg.key,query,evidence,music,true,true);
        webFailed=!ok;
    }
    if(ok&&!cancelled){
        ok=direct::reply(cfg.key,instructions,text,answer,
            lookup?JsonArrayConst():test?example.as<JsonArrayConst>():manager::history.as<JsonArrayConst>(),
            music,evidence.as<JsonObjectConst>());
        if(ok&&!test&&!probe){
            if(lookup)manager::remember(text,evidence["summary"].as<String>(),evidence["sources"].as<JsonArrayConst>());
            else if(answer.length()&&answer.length()<=3072)manager::remember(text,answer);
            if(lookup&&place.length()&&manager::history.size())
                manager::history[manager::history.size()-1]["place"]=place;
        }
    }
    music.stop();
    if(ok)direct::step("done");
    else event(String("OpenAI failed ")+direct::stage+" HTTP="+direct::http+" TLS="+direct::tlsError);
    WiFi.setSleep(sleep);
    memset(encoded,0,sizeof encoded);
    if(cancelled){play(prompt::cancelled());event("İptal edildi.");}
    else if(noVoice){play(prompt::noVoice());event("Konuşma algılanamadı. Tekrar deneyin.");}
    else if(webFailed){play(prompt::webFailed());event("Web araması doğrulanamadı.");}
    else if(!ok){play(prompt::errorTone());event("İşlem başarısız.");}
    ready();
}
