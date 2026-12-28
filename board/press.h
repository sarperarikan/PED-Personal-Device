#pragma once
#include <stdint.h>
struct Press;
extern "C" int os_accept(Press*,uint32_t,uint32_t,uint32_t);
// Matched by the Rust #[repr(C)] Pair. Only the input loop owns this state.
struct Press {
    uint32_t key=0,at=0;
    void resetPair(){key=0;}
    bool accept(uint32_t code,bool enabled){return os_accept(this,code,millis(),enabled)!=0;}
};
