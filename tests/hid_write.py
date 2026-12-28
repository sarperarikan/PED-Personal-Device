"""Test the actual press/release adapter and the lifetime of a bonded subscription."""
from pathlib import Path
import tempfile,subprocess
root=Path(__file__).resolve().parents[1]
src=(root/'board/radio.cpp').read_text(encoding='utf8')
tap=src[src.index('extern "C" int ami_hid_tap'):].split('#if CONFIG_LWIP')[0]
code=r"""
#include <array>
#include <vector>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cassert>
using Report=std::array<uint8_t,8>;
struct BLE2902 {
    bool enabled=false;
    bool getNotifications(){return enabled;}
    void setNotifications(bool b){enabled=b;}
};
struct BLECharacteristic {
    BLE2902 cccd;
    Report current{};
    std::vector<Report> sent;
    void setValue(uint8_t *data,size_t n){assert(n==8); memcpy(current.data(),data,n);}
    void notify();
};
BLECharacteristic normal,boot;
auto input=&normal,bootInput=&boot;
BLE2902 *notifications(BLECharacteristic *c){return &c->cccd;}
std::atomic<bool> bootProtocol{false};
bool secure=true;
bool connected(){return secure;}
void delay(int){}
struct BLECharacteristicCallbacks {
    enum Status{SUCCESS_NOTIFY,ERROR_GATT};
    virtual void onStatus(BLECharacteristic*,Status,uint32_t){}
};
#include <map>
#include <string>
static std::map<std::string,uint8_t> memory;
struct Preferences{
 bool begin(const char*,bool){return true;}
 bool isKey(const char*k){return memory.count(k)!=0;}
 uint8_t getUChar(const char *k,uint8_t d){return memory.count(k)?memory[k]:d;}
 void putUChar(const char *k,uint8_t v){memory[k]=v;}
};
""" + (root/'board/hid_subscriptions.h').read_text() + "\nstruct Delivery final" + src.split('struct Delivery final')[1].split('bool connected()')[0] + """
void BLECharacteristic::notify(){
    if(cccd.enabled)sent.push_back(current);
    delivery.onStatus(this,cccd.enabled?BLECharacteristicCallbacks::SUCCESS_NOTIFY:BLECharacteristicCallbacks::ERROR_GATT,0);
}
""" + tap + r"""
int main(){
    Report a={0,0,4}, empty{};
    uint8_t phone[]={1,2,3,4,5,6},other[]={1,2,3,4,5,7};
    HidSubscriptions before;
    before.setup(&normal.cccd,&boot.cccd);
    before.secure(phone,true);
    normal.cccd.enabled=true;
    before.change(0,true);
    assert(ami_hid_tap(a.data())==0);
    assert(normal.sent[0]==a && normal.sent[1]==empty);
    normal.cccd.enabled=false; // GATT server recreated after a reboot
    HidSubscriptions after;
    after.setup(&normal.cccd,&boot.cccd);
    after.reset();
    after.secure(phone,false);
    assert(!boot.cccd.enabled);
    if(ami_hid_tap(a.data())!=0){puts("Bonded reconnect: report lost");return 1;}
    assert(normal.sent.size()==4 && normal.sent[2]==a && normal.sent[3]==empty);
    after.reset();after.secure(other,true);
    assert(ami_hid_tap(a.data())==-7);
    after.reset();after.secure(other,false);
    assert(ami_hid_tap(a.data())==-7);
    uint8_t legacy[]={1,2,3,4,5,8};
    after.reset();after.secure(legacy,false,false);
    assert(ami_hid_tap(a.data())==-7);
    after.reset();after.secure(legacy,false);
    if(ami_hid_tap(a.data())!=0){puts("Legacy bonded keyboard: no previous CCCD record");return 2;}
    assert(normal.sent.size()==6&&normal.sent[4]==a&&normal.sent[5]==empty);
    after.change(0,false);after.reset();after.secure(legacy,false);
    assert(ami_hid_tap(a.data())==-7);
    after.reset();after.change(0,false);after.secure(phone,false);
    assert(ami_hid_tap(a.data())==-7);
    after.reset();after.secure(phone,false);
    assert(ami_hid_tap(a.data())==-7);
    after.change(0,true);after.reset();after.secure(phone,true);
    assert(ami_hid_tap(a.data())==-7);
    secure=false;
    puts("HID report, release, reconnect, per-peer isolation and opt-out PASS");
    assert(ami_hid_tap(a.data())!=0 && normal.sent.size()==6);
}
"""
with tempfile.TemporaryDirectory() as d:
    Path(d,'test.cpp').write_text(code,encoding="utf8")
    subprocess.run(['cl','/nologo','/EHsc','/std:c++17','test.cpp'],cwd=d,check=True)
    raise SystemExit(subprocess.call([str(Path(d,'test.exe'))],cwd=d))
