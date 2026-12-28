#include "../board/mode_switch.h"
#include <cassert>
#include <initializer_list>
int main(){
    for(auto id:{53,58}){
        ModeSwitch req;
        for(auto key:{104,72,8,127}){
            for(auto elapsed:{600,1200,1300}){
                req.request(id,0);
                assert(!req.poll(key,elapsed));
                assert(!req.poll(0,4500));
            }
        }
        req.request(id,UINT32_MAX-99);
        assert(!req.poll(0,1099));
        assert(req.poll(0,1100)==uint32_t(id));
        assert(!req.poll(0,1101));
    }
}
