#pragma once
#include <mdns.h>
#include <AsyncUDP.h>

namespace panelName {
constexpr char host[]="accessimind";
constexpr char local[]="accessimind.local";

bool accepts(String authority,String origin,const String& ip){
    authority.toLowerCase();
    if(authority.endsWith(":443"))authority.remove(authority.length()-4);
    if(authority!=ip && authority!=host && authority!=local)return false;
    origin.toLowerCase();
    return !origin.length() || origin=="https://"+authority || origin=="https://"+authority+":443";
}

// Windows single-label lookup on LANs without DHCP name registration.
// Only answer a single NB/IN query for our own padded workstation name.
AsyncUDP nbns;
void answer(AsyncUDPPacket& packet){
    if(packet.length()!=50)return;
    const uint8_t* q=packet.data();
    const uint8_t counts[]={0,1,0,0,0,0,0,0,32};
    const uint8_t tail[]={0,0,32,0,1};
    if(q[2]&0xfe || memcmp(q+4,counts,sizeof counts) || memcmp(q+45,tail,sizeof tail))return;
    for(unsigned i=0;i<16;i++){
        unsigned c=i<sizeof(host)-1?toupper(host[i]):(i==15?0:' ');
        if(q[13+i*2]!='A'+(c>>4) || q[14+i*2]!='A'+(c&15))return;
    }
    IPAddress ip=WiFi.localIP();
    uint32_t mask=WiFi.subnetMask();
    if(!mask || !uint32_t(ip) || ((uint32_t(packet.remoteIP())^uint32_t(ip))&mask))return;
    uint8_t reply[62]={q[0],q[1],0x85,0,0,0,0,1};
    memcpy(reply+12,q+12,38);
    reply[53]=60; // TTL
    reply[55]=6;
    for(int i=0;i<4;i++)reply[58+i]=ip[i];
    packet.write(reply,sizeof reply);
}

bool active=false;
void start(){
    nbns.onPacket(answer);
    nbns.listen(137);
    active=mdns_init()==ESP_OK;
    if(active && mdns_hostname_set(host)==ESP_OK)
        mdns_service_add(nullptr,"_https","_tcp",443,nullptr,0);
}
void stop(){
    nbns.close();
    if(active)mdns_free();
    active=false;
}
}
