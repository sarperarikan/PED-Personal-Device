#pragma once
#include <stdint.h>
#include <string.h>
#include <mutex>

// Tie a physical reply to the current peer and prompt. A disconnect or
// timeout invalidates outstanding UI actions, even if the number repeats.
class HidConfirmation {
    std::mutex lock;
    uint8_t peer[6]{};
    uint32_t opened=0, sequence=0, active=0;
public:
    void begin(const uint8_t *address,uint32_t now){
        std::lock_guard<std::mutex> guard(lock);
        memcpy(peer,address,6);
        opened=now;
        if(!++sequence)++sequence;
        active=sequence;
    }
    void clear(){
        std::lock_guard<std::mutex> guard(lock);
        active=0;
        memset(peer,0,6);
    }
    uint32_t pending(){
        std::lock_guard<std::mutex> guard(lock);
        return active;
    }
    bool take(uint32_t id,uint32_t now,uint8_t *address,bool &accept){
        std::lock_guard<std::mutex> guard(lock);
        if(!active||active!=id)return false;
        if(uint32_t(now-opened)>=26000)accept=false;
        memcpy(address,peer,6);
        memset(peer,0,6);
        active=0;
        return true;
    }
};
