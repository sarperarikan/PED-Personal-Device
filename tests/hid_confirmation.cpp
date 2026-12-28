#include "../board/hid_confirmation.h"
#include <cassert>
int main(){
 HidConfirmation c;
 uint8_t peer[]={1,2,3,4,5,6},addr[6]={};
 bool ok=true;
 assert(!c.take(0,0,addr,ok));
 c.begin(peer,100);
 auto first=c.pending();
 c.clear();
 c.begin(peer,101);
 assert(!c.take(first,102,addr,ok));
 auto id=c.pending();
 assert(c.take(id,1000,addr,ok)&&ok&&!memcmp(addr,peer,6));
 assert(!c.take(id,1100,addr,ok));
 c.begin(peer,4000);
 assert(c.take(c.pending(),30000,addr,ok)&&!ok);
 c.begin(peer,0xfffffff0);
 assert(c.take(c.pending(),10,addr,ok)&&!ok);
}
