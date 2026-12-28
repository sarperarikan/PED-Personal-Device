"""Replay the ESP32 callbacks used by the keyboard without a phone or a real PIN."""
from pathlib import Path
import subprocess, tempfile
root=Path(__file__).resolve().parents[1]
src=(root/'board/radio.cpp').read_text(encoding='utf8')
security=src.split('struct Security final',1)[1].split('struct Protocol final',1)[0]
links=src.split('struct Connections final',1)[1].split('BLE2902* notifications',1)[0]
code=r"""
#include <atomic>
struct { void clear(){} } comparison;
#include <cassert>
#include <cstdint>
#include <cstdio>
#define override
struct BLEServer {};
struct HidSubscriptions { void reset(){} void secure(int,bool,bool){} };
struct BLEServerCallbacks {};
struct BLESecurityCallbacks {};
struct BLEDevice { static void startAdvertising(){} };
struct esp_ble_auth_cmpl_t { bool success; unsigned auth_mode; int bd_addr; unsigned fail_reason; };
enum { ESP_LE_AUTH_REQ_SC_MITM=12, ESP_LE_AUTH_BOND=1 };
static void esp_ble_gap_disconnect(int){}
std::atomic<bool> authenticated{false},bootProtocol{false};
std::atomic<uint32_t> passkey{0};
""" + "std::atomic<uint32_t> hidNotice"+src.split('std::atomic<uint32_t> hidNotice',1)[1].split('struct Security final',1)[0] + """
struct Security final""" + security + """
struct Connections final""" + links + """
int main(){
    Security auth;
    Connections link;
    link.onConnect(nullptr);
    auth.onPassKeyNotify(123456);
    auto first=passkey.load();
    auth.onAuthenticationComplete({false,0,0,4});
    link.onDisconnect(nullptr);
    if(authenticated)return 1;
    if(passkey.load()==first){puts("Stale code still available");return 9;}
    if((ami_hid_events() & 255)!=170)return 2;
    if(ami_hid_events()!=0)return 3;
    link.onConnect(nullptr);
    auth.onPassKeyNotify(123456);
    if(ami_hid_events()!=172)return 4;
    if(first!=passkey.load())return 5;
    auth.onAuthenticationComplete({true,12,0,0});
    if(!authenticated || passkey.load()==first)return 6;
    link.onDisconnect(nullptr);
    if(ami_hid_events()!=171)return 7;
    auth.onAuthenticationComplete({true,1,0,0});
    if(authenticated)return 8;
    puts("HID retry, disconnect and authentication PASS");
}
"""
with tempfile.TemporaryDirectory() as d:
    Path(d,'test.cpp').write_text(code,encoding="utf8")
    subprocess.run(['cl','/nologo','/EHsc','/std:c++17','test.cpp'],cwd=d,check=True)
    raise SystemExit(subprocess.call([str(Path(d,'test.exe'))],cwd=d))
