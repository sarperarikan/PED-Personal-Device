#pragma once
#include <stdint.h>

// Keep the request in ordinary RAM. A reset before commit must not enter BLE.
struct ModeSwitch {
    uint32_t mode=0, since=0;
    void request(uint32_t id,uint32_t now){ mode=id; since=now; }
    uint32_t poll(int key,uint32_t now){
        if(key=='h'||key=='H'||key==8||key==127) mode=0;
        if(!mode||uint32_t(now-since)<1200) return 0;
        auto result=mode;
        mode=0;
        return result;
    }
};
