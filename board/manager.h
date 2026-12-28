#pragma once
#include "panel.h"

#include <esp_https_server.h>
#include "panel_ops.h"
#include "panel_name.h"
#include "identity.h"
namespace manager {

httpd_handle_t handle=nullptr;
String header(httpd_req_t* r,const char* name){
    char buf[128];
    if(!httpd_req_get_hdr_value_len(r,name))return "";
    return httpd_req_get_hdr_value_str(r,name,buf,sizeof buf)==ESP_OK?String(buf):String("!");
}
esp_err_t sendReply(httpd_req_t* r,const char* status,const char* data,bool html=false){
    httpd_resp_set_status(r,status);
    httpd_resp_set_type(r,html?"text/html; charset=utf-8":"application/json");
    httpd_resp_set_hdr(r,"Cache-Control","no-store");
    httpd_resp_set_hdr(r,"Connection","close");
    httpd_resp_set_hdr(r,"X-Content-Type-Options","nosniff");
    httpd_resp_set_hdr(r,"Content-Security-Policy","default-src 'none'; style-src 'unsafe-inline'; img-src blob:; media-src blob:; script-src 'unsafe-inline'; connect-src 'self'; frame-ancestors 'none'; base-uri 'none'; form-action 'none'");
    httpd_resp_send(r,data,HTTPD_RESP_USE_STRLEN);
    return ESP_FAIL; // Release this TLS session immediately.
}
esp_err_t request(httpd_req_t* r){
    String host=header(r,"Host"),origin=header(r,"Origin");
    if(!panelName::accepts(host,origin,identity::ip))return sendReply(r,"403 Forbidden","{}");
    if(!strcmp(r->uri,"/"))return sendReply(r,"200 OK",panelHtml,true);
    int auth=authorize(header(r,"X-AccessiMind")=="1"?header(r,"X-Panel-Pin"):String());
    if(auth==429)return sendReply(r,"429 Too Many Requests","{}");
    if(auth!=200)return sendReply(r,"401 Unauthorized","{}");
    if(!strncmp(r->uri,"/upload?",8)||!strcmp(r->uri,"/download"))return transferFile(r);
    Job j;j.route=r->uri;
    if(r->method==HTTP_POST){
        if(!header(r,"Content-Type").startsWith("application/json")||!r->content_len||
           r->content_len>4096||!j.body.reserve(r->content_len))return sendReply(r,"400 Bad Request","{}");
        uint32_t start=millis();
        while(j.body.length()<r->content_len){
            char part[512];
            int n=httpd_req_recv(r,part,std::min(sizeof part,r->content_len-j.body.length()));
            if(n<=0||millis()-start>4500||memchr(part,0,n)||!j.body.concat(part,n))return ESP_FAIL;
        }
    }
    pending.store(&j);
    uint32_t start=millis();
    while(!j.done.load()){
        Job* expected=&j;
        if(millis()-start>1500&&pending.compare_exchange_strong(expected,nullptr))
            return sendReply(r,"503 Busy","{}");
        delay(2);
    }
    if(!j.result.length())return sendReply(r,"503 Busy","{}");
    return sendReply(r,j.bad?"400 Bad Request":"200 OK",j.result.c_str());
}
void unpublish(){
    if(handle){panelName::stop();httpd_ssl_stop(handle);handle=nullptr;}
}
bool publish(IPAddress ip){
    String host=ip.toString();
    if(handle&&host==identity::ip)return true;
    unpublish();
    if(identity::ip.length()&&host!=identity::ip)code.store(-1);
    if(!identity::ensure(host,true))return false;
    httpd_ssl_config_t c=HTTPD_SSL_CONFIG_DEFAULT();
    c.httpd.stack_size=13312;c.httpd.max_open_sockets=1;c.httpd.lru_purge_enable=true;
    c.httpd.recv_wait_timeout=3;c.httpd.send_wait_timeout=3;
    c.cacert_pem=(const uint8_t*)identity::cert.c_str();c.cacert_len=identity::cert.length()+1;
    c.prvtkey_pem=(const uint8_t*)identity::key.c_str();c.prvtkey_len=identity::key.length()+1;
    if(httpd_ssl_start(&handle,&c)!=ESP_OK){handle=nullptr;return false;}
    for(auto path:{"/","/state","/save","/agents","/action","/download","/upload"}){
        httpd_uri_t route={};route.uri=path;route.handler=request;
        route.method=(!strcmp(path,"/")||!strcmp(path,"/state"))?HTTP_GET:HTTP_POST;
        if(httpd_register_uri_handler(handle,&route)!=ESP_OK){unpublish();return false;}
    }
    panelName::start();
    return true;
}
}
