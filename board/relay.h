#pragma once
#include "roots.h"
#include "personal.h"
// One request to the selected gateway. Never retry against a different
// destination or redirect the bearer token. The caller owns the recording.
namespace relay {
struct Channel final : direct::Speech {
    const String hostname;
    const uint16_t portNumber;
    const bool local;
    Channel(WaitingMusic& music,const String& h,uint16_t p,const String& path)
        :direct::Speech(music),hostname(h),portNumber(p),
         local(!agents::active().paired&&privateHub(h,p,path)){
        rate=16000;
    }
    static void handshakeRelay(void* context){
        auto& r=*static_cast<Channel*>(context);
        const String pin=agents::active().pin;
        if(pin.length())r.tls.setInsecure();
        else if(r.local)r.tls.setCACert(HUB_CA);

        else r.tls.setCACertBundle(publicRoots);
        r.tls.setHandshakeTimeout(10);
        r.connected=r.tls.connect(r.hostname.c_str(),r.portNumber,9000);
        if(r.connected&&pin.length()&&(pin.length()!=64||trust::fingerprint(r.tls)!=pin)){r.tls.stop();r.connected=false;}
        r.done.store(true);
        vTaskDelete(nullptr);
    }
    bool open(){
        if(time(nullptr)<1700000000)configTime(0,0,"pool.ntp.org","time.google.com");
        while(time(nullptr)<1700000000){
            if(!active()||millis()-started>14000)return false;
            delay(4);
        }
        if(!active()||xTaskCreatePinnedToCore(handshakeRelay,"ami-relay",12288,this,1,nullptr,0)!=pdPASS)
            return false;
        // Join the worker before any return, even on cancellation.
        while(!done.load()){active();delay(3);}
        if(!connected)event("Ses geçidine güvenli bağlantı kurulamadı.");
        poll();
        return connected&&active();
    }
    bool upload(const String& path,const String& token,const String& text,unsigned frames,bool web){
        const bool voice=!text.length(),packed=voice&&local&&!web;
        if(web&&!voice)return false;
        const size_t length=voice?(packed?frames*samples/2:frames*samples*2):text.length();
        char h[512];
        int n=snprintf(h,sizeof h,"POST %s/%s HTTP/1.1\r\nHost: %s:%u\r\n"
            "Connection: close\r\nContent-Type: %s\r\nContent-Length: %u\r\nAuthorization: Bearer ",
            path.c_str(),web?(english?"voice-web-en":"voice-web"):packed?"voice-ima":voice?"voice":"say",hostname.c_str(),unsigned(portNumber),
            voice?"application/octet-stream":"text/plain; charset=utf-8",unsigned(length));
        if(n<=0||size_t(n)>=sizeof h||!send(h,n)||!send(token.c_str(),token.length())||!send("\r\n\r\n"))
            return false;
        if(!voice)return send(text.c_str(),length);
        if(packed)return send(encoded,length);
        Codec codec;
        for(unsigned b=0;b<frames;b++){
            for(int i=0;i<samples;i+=2){
                auto pair=encoded[(b*samples+i)/2];
                pcm[0][i]=codec.decode(pair&15);
                pcm[0][i+1]=codec.decode(pair>>4);
            }
            if(!send(pcm[0],samples*2))return false;
        }
        return true;
    }
    bool playback(bool voice,int* http){
        String s;
        if(!line(s)||(!s.startsWith("HTTP/1.0 ")&&!s.startsWith("HTTP/1.1 ")))return false;
        int status=s.substring(9).toInt();
        if(http)*http=status;
        if(status!=200){
            noVoice=voice&&status==422;
            event("Ses geçidi HTTP "+String(status));
            return false;
        }
        size_t length=0;
        bool binary=false;
        for(unsigned i=0;;++i){
            if(i>=64||!line(s))return false;
            if(!s.length())break;
            int colon=s.indexOf(':');
            if(colon<=0)return false;
            String name=s.substring(0,colon),value=s.substring(colon+1);
            name.trim();value.trim();
            if(name.equalsIgnoreCase("Content-Length")){
                if(length||!value.length()||value.length()>7)return false;
                for(size_t j=0;j<value.length();++j){
                    if(value[j]<'0'||value[j]>'9')return false;
                    length=length*10+value[j]-'0';
                }
                if(!length||length>1920000||length%2)return false;
            }else if(name.equalsIgnoreCase("Content-Type")){
                binary=value.equalsIgnoreCase("application/octet-stream");
            }else if(name.equalsIgnoreCase("Transfer-Encoding")||name.equalsIgnoreCase("Content-Encoding"))
                return false;
        }
        if(!binary||!length)return false;
        fifo.reset(new(std::nothrow) Fifo);
        lock=xSemaphoreCreateMutex();
        if(!fifo||!lock)return false;
        started=millis();
        while(length){
            size_t count=std::min<size_t>(length,4096);
            if(!receive(encoded,count)||!pushPCM(count))return false;
            length-=count;
        }
        return finish();
    }
};

static bool run(const String& host,uint16_t port,const String& path,const String& token,
                const String& text,unsigned frames,WaitingMusic& music,bool web,int* http){
    if(cancelled||!port||!host.length()||host.length()>128||host.endsWith(".")||
       host.equalsIgnoreCase("api.openai.com")||path.length()>128||!validPath(path.c_str())||
       strlen(path.c_str())!=path.length()||!token.length()||token.length()>256||token.startsWith("sk-")||
       text.length()>512||(!text.length()&&(!frames||frames>blocks)))return false;
    for(size_t i=0;i<host.length();++i){
        char c=host[i];
        if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='.'||c=='-'))return false;
    }
    for(size_t i=0;i<token.length();++i)if(token[i]<'!'||token[i]>'~')return false;
    Channel r(music,host,port,path);
    if(r.hostname.length()!=host.length())return false;
    screen("waiting","Ses gecidi");
    return r.open()&&r.upload(path,token,text,frames,web)&&r.playback(!text.length(),http);
}
} // namespace relay
