"""Run the firmware's manufacturer setup against the installed ESP32 BLE methods."""
from pathlib import Path
import os, re, subprocess, tempfile
root = Path(__file__).resolve().parents[1]
packages = Path(os.environ.get("PLATFORMIO_PACKAGES_DIR", Path.home()/".platformio/packages"))
sdk = (packages/"framework-arduinoespressif32/libraries/BLE/src/BLEHIDDevice.cpp").read_text()
methods = re.findall(r'(?:BLECharacteristic\*|void) BLEHIDDevice::manufacturer\([^)]*\) \{.*?\n\}', sdk, re.S)
assert len(methods) == 2
src = (root/"board/radio.cpp").read_text(encoding="utf8")
setup = src.split("hid.protocolMode()->setCallbacks(&protocol);", 1)[1].split("hid.pnp(", 1)[0]
code = r"""
#include <string>
#include <cstdint>
struct BLECharacteristic {
    enum {PROPERTY_READ=1};
    std::string value;
    void setValue(std::string s){value=s;}
};
struct Service {
    BLECharacteristic item;
    BLECharacteristic *createCharacteristic(uint16_t id, int) {
        return id==0x2a29 ? &item : nullptr;
    }
};
struct BLEHIDDevice {
    Service *m_deviceInfoService;
    BLECharacteristic *m_manufacturerCharacteristic=nullptr;
    BLECharacteristic *manufacturer();
    void manufacturer(std::string);
};
""" + "\n".join(methods) + """
int main(){
    Service service;
    BLEHIDDevice hid{&service};
""" + setup + """
    return service.item.value=="AccessiMind" ? 0 : 1;
}
"""
with tempfile.TemporaryDirectory() as tmp:
    p = Path(tmp)/"manufacturer.cpp"
    p.write_text(code,encoding="utf8")
    subprocess.run(["cl","/nologo","/EHsc","/std:c++17",p.name],cwd=tmp,check=True)
    import ctypes
    ctypes.windll.kernel32.SetErrorMode(3)
    rc = subprocess.run([str(p.with_suffix(".exe"))],cwd=tmp).returncode
    assert not rc, f"BLE manufacturer setup failed: {rc & 0xffffffff:#x}"
    print("BLE manufacturer characteristic PASS")
