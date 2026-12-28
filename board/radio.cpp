// Thin SDK adapters. Rust owns key mapping, IR wire format and registry policy.
#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEHIDDevice.h>
#include <BLESecurity.h>
#include <Preferences.h>
#include "hid_subscriptions.h"
#include <WiFi.h>
#include <atomic>
#include "hid_confirmation.h"
#include <driver/rmt.h>

namespace {
constexpr size_t recordSize=44;
Preferences remotes;
bool remoteSlot(uint8_t slot,char *key){
    static bool opened=false;
    if(slot>=16)return false;
    if(!opened)opened=remotes.begin("ami-ir-v1",false);
    snprintf(key,5,"r%02u",unsigned(slot));
    return opened;
}
}

extern "C" int ami_ir_read(uint8_t slot,uint8_t* dest){
    char key[5];
    if(!dest||!remoteSlot(slot,key))return -3;
    if(!remotes.isKey(key))return 0;
    return remotes.getBytesLength(key)==recordSize &&
           remotes.getBytes(key,dest,recordSize)==recordSize ? 1:-3;
}

extern "C" int ami_ir_set(uint8_t slot,const uint8_t* src){
    char key[5];
    if(!remoteSlot(slot,key))return -3;
    bool ok=src?remotes.putBytes(key,src,recordSize)==recordSize:remotes.remove(key);
    return ok?0:-3;
}

// The ADV has a transmitter only. RMT clocks an NEC carrier without busy-waiting.
extern "C" int ami_ir_tx(uint32_t frame){
    rmt_config_t cfg{};
    cfg.rmt_mode=RMT_MODE_TX;
    cfg.channel=RMT_CHANNEL_2;
    cfg.gpio_num=GPIO_NUM_44;
    cfg.clk_div=80; // APB 80 MHz, one tick per microsecond
    cfg.mem_block_num=1;
    cfg.tx_config.carrier_level=RMT_CARRIER_LEVEL_HIGH;
    cfg.tx_config.idle_output_en=true;
    cfg.tx_config.idle_level=RMT_IDLE_LEVEL_LOW;
    cfg.tx_config.carrier_en=true;
    cfg.tx_config.carrier_freq_hz=38000;
    cfg.tx_config.carrier_duty_percent=33;
    if(rmt_config(&cfg)!=ESP_OK || rmt_driver_install(cfg.channel,0,0)!=ESP_OK)return -3;
    rmt_item32_t wave[34]={};
    for(unsigned i=0;i<34;i++){
        wave[i].level0=1;
        wave[i].duration0=i==0?9000:560;
        wave[i].level1=0;
        wave[i].duration1=i==0?4500:i==33?0:((frame>>(i-1))&1)?1690:560;
    }
    bool ok=rmt_write_items(cfg.channel,wave,34,true)==ESP_OK;
    return rmt_driver_uninstall(cfg.channel)==ESP_OK && ok?0:-3;
}

namespace {
// Report ID 1, six-key rollover, eight modifiers, LED output.
uint8_t keyboardMap[]={
  0x05,0x01,0x09,0x06,0xa1,0x01,0x85,0x01,
  0x05,0x07,0x19,0xe0,0x29,0xe7,0x15,0x00,0x25,0x01,
  0x75,0x01,0x95,0x08,0x81,0x02,0x95,0x01,0x75,0x08,0x81,0x01,
  0x95,0x05,0x75,0x01,0x05,0x08,0x19,0x01,0x29,0x05,0x91,0x02,
  0x95,0x01,0x75,0x03,0x91,0x01,
  0x95,0x06,0x75,0x08,0x15,0x00,0x25,0x73,0x05,0x07,
  0x19,0x00,0x29,0x73,0x81,0x00,0xc0
};
std::atomic<bool> authenticated{false};
std::atomic<uint32_t> passkey{UINT32_MAX};
std::atomic<bool> bootProtocol{false};
BLECharacteristic *input=nullptr,*bootInput=nullptr;
BLEServer* server=nullptr;
constexpr int paired=1000000;

// Last state wins if the phone disconnects before the next UI tick.
// Never send passkeys, addresses or key material through the diagnostics.
HidConfirmation comparison;
std::atomic<uint32_t> hidNotice{0};
std::atomic<bool> hidRejected{false};
extern "C" uint32_t ami_hid_events(){return hidNotice.exchange(0);}

static HidSubscriptions subscriptions;
static bool freshPairing=false;
struct Security final : BLESecurityCallbacks{
    uint32_t onPassKeyRequest() override{return passkey.load();}
    void onPassKeyNotify(uint32_t code) override{
        passkey.store(code);
        hidNotice.store(172);
    }
    bool onSecurityRequest() override{return true;}
    bool onConfirmPIN(uint32_t) override{return false;}
    void onAuthenticationComplete(esp_ble_auth_cmpl_t auth) override{
        bool ok=auth.success && ((auth.auth_mode&ESP_LE_AUTH_REQ_SC_MITM)==ESP_LE_AUTH_REQ_SC_MITM);
        passkey.store(UINT32_MAX);
        comparison.clear();
        if(ok)subscriptions.secure(auth.bd_addr,freshPairing,(auth.auth_mode&ESP_LE_AUTH_BOND)!=0);
        authenticated.store(ok);
        hidRejected.store(!ok);
        if(ok)hidNotice.store(106);
        else {
            hidNotice.store(170u | (uint32_t(auth.fail_reason)<<8));
            esp_ble_gap_disconnect(auth.bd_addr);
        }
    }
};
struct Protocol final : BLECharacteristicCallbacks{
    void onWrite(BLECharacteristic* ch) override{
        auto v=ch->getValue();
        if(v.length()==1)bootProtocol.store(v[0]==0);
    }
};
struct Connections final : BLEServerCallbacks{
    void onConnect(BLEServer*) override{
        comparison.clear();
        authenticated.store(false);
        freshPairing=false;
        subscriptions.reset();
        passkey.store(UINT32_MAX);
        hidRejected.store(false);
        hidNotice.store(1);
    }
    void onDisconnect(BLEServer*) override{
        passkey.store(UINT32_MAX);
        comparison.clear();
        bool wasPaired=authenticated.exchange(false);
        subscriptions.reset();
        if(!hidRejected.load())hidNotice.store(wasPaired?171:170);
        bootProtocol.store(false);
        BLEDevice::startAdvertising();
    }
};
BLE2902* notifications(BLECharacteristic* ch){
    return static_cast<BLE2902*>(ch->getDescriptorByUUID(BLEUUID(uint16_t(0x2902))));
}
struct Subscribe final : BLEDescriptorCallbacks {
    void onWrite(BLEDescriptor* desc) override{
        if(desc->getLength()!=2)return;
        subscriptions.change(desc==notifications(bootInput),desc->getValue()[0]&1);
    }
};
struct Delivery final : BLECharacteristicCallbacks {
    bool sent=false;
    void onStatus(BLECharacteristic*,Status s,uint32_t) override{sent=s==SUCCESS_NOTIFY;}
    bool send(BLECharacteristic* ch,uint8_t* data){
        sent=false;
        ch->setValue(data,8);
        ch->notify();
        return sent;
    }
} delivery;
bool connected(){
    return authenticated.load()&&server&&server->getConnectedCount()==1;
}
}

extern "C" uint32_t ami_hid_pending(){return comparison.pending();}
extern "C" bool ami_hid_reply(uint32_t id,bool yes){
    esp_bd_addr_t peer{};
    if(!comparison.take(id,millis(),peer,yes))return false;
    passkey.store(UINT32_MAX);
    if(esp_ble_confirm_reply(peer,yes)!=ESP_OK){
        esp_ble_gap_disconnect(peer);
        return false;
    }
    return true;
}

// Arduino's onConfirmPIN replies synchronously. The GAP handler leaves the
// request pending while the user listens and explicitly accepts or rejects.
static void keyboardGap(esp_gap_ble_cb_event_t event,esp_ble_gap_cb_param_t *param){
    static Security securityEvents;
    auto &s=param->ble_security;
    switch(event){
    case ESP_GAP_BLE_NC_REQ_EVT:
        freshPairing=true;
        comparison.begin(s.key_notif.bd_addr,millis());
        passkey.store(s.key_notif.passkey);
        hidNotice.store(175);
        break;
    case ESP_GAP_BLE_PASSKEY_NOTIF_EVT:
        comparison.clear();
        freshPairing=true;
        securityEvents.onPassKeyNotify(s.key_notif.passkey);
        break;
    case ESP_GAP_BLE_AUTH_CMPL_EVT:
        securityEvents.onAuthenticationComplete(s.auth_cmpl);
        break;
    case ESP_GAP_BLE_PASSKEY_REQ_EVT:
        esp_ble_passkey_reply(s.ble_req.bd_addr,false,0);
        break;
    default:break;
    }
}

extern "C" unsigned ami_hid_link(){
    if(!input||!server)return 0;
    return (server->getConnectedCount()==1?1u:0u)|(authenticated.load()?2u:0u)|
        (notifications(input)->getNotifications()?4u:0u)|
        (notifications(bootInput)->getNotifications()?8u:0u)|(bootProtocol.load()?16u:0u);
}
extern "C" int ami_hid_status(){
    if(!input)return -6;
    if(connected())return paired;
    auto code=passkey.load();
    return code<=999999?int(code):-6;
}

extern "C" int ami_hid_init(){
    if(input)return ami_hid_status();
    if(WiFi.getMode()!=WIFI_OFF || ESP.getFreeHeap()<100000)return -6;
    BLEDevice::init("AccessiMind Keys");
    if(!BLEDevice::getInitialized())return -3;
    static Connections links;
    static Protocol protocol;
    BLEDevice::setCustomGapHandler(keyboardGap);
    BLEDevice::setEncryptionLevel(ESP_BLE_SEC_ENCRYPT_MITM);
    BLESecurity security;
    // DisplayYesNo allows authenticated comparison with a phone.
    security.setCapability(ESP_IO_CAP_IO);
    security.setKeySize(16);
    security.setInitEncryptionKey(ESP_BLE_ENC_KEY_MASK|ESP_BLE_ID_KEY_MASK);
    security.setAuthenticationMode(ESP_LE_AUTH_REQ_SC_MITM_BOND);
    security.setRespEncryptionKey(ESP_BLE_ENC_KEY_MASK|ESP_BLE_ID_KEY_MASK);
    server=BLEDevice::createServer();
    server->setCallbacks(&links);
    static BLEHIDDevice hid(server);
    input=hid.inputReport(1);
    bootInput=hid.bootInput();
    input->setAccessPermissions(ESP_GATT_PERM_READ_ENC_MITM);
    bootInput->setAccessPermissions(ESP_GATT_PERM_READ_ENC_MITM);
    static Subscribe subscriptionEvents;
    subscriptions.setup(notifications(input),notifications(bootInput));
    for(auto ch:{input,bootInput}){
        ch->setCallbacks(&delivery);
        notifications(ch)->setCallbacks(&subscriptionEvents);
        auto desc=notifications(ch);
        desc->setAccessPermissions(ESP_GATT_PERM_READ_ENC_MITM|ESP_GATT_PERM_WRITE_ENC_MITM);
    }
    for(auto ch:{hid.outputReport(1),hid.bootOutput(),hid.protocolMode()}){
        ch->setAccessPermissions(ESP_GATT_PERM_READ_ENC_MITM|ESP_GATT_PERM_WRITE_ENC_MITM);
    }
    hid.protocolMode()->setCallbacks(&protocol);
    // Arduino ESP32 creates the optional 0x2A29 characteristic only here.
    auto manufacturer=hid.manufacturer();
    if(manufacturer)manufacturer->setValue("AccessiMind");
    hid.pnp(2,0x3a30,0x0110,0x0001);
    hid.hidInfo(0,2);
    hid.reportMap(keyboardMap,sizeof(keyboardMap));
    hid.startServices();
    auto adv=BLEDevice::getAdvertising();
    adv->setAppearance(HID_KEYBOARD);
    adv->addServiceUUID(hid.hidService()->getUUID());
    adv->setScanResponse(true);
    BLEDevice::startAdvertising();
    return 0; // Advertising, no code yet.
}

// One physical press per call. Explicit release prevents stuck modifiers.
extern "C" int ami_hid_tap(const uint8_t* report){
    if(!report||!connected())return -6;
    auto ch=bootProtocol.load()?bootInput:input;
    if(!notifications(ch)->getNotifications())return -7;
    uint8_t data[8];memcpy(data,report,sizeof data);
    if(!delivery.send(ch,data))return -8;
    delay(9);
    memset(data,0,sizeof data);
    if(!connected())return -6;
    return delivery.send(ch,data)?0:-8;
}

#if CONFIG_LWIP_IP_FORWARD && CONFIG_LWIP_IPV4_NAPT && CONFIG_LWIP_L2_TO_L3_COPY
#include <esp_netif.h>
#include <lwip/lwip_napt.h>
#include <lwip/tcpip.h>
#include <lwip/netif.h>
#include <dhcpserver/dhcpserver.h>

namespace {
IPAddress routerAddress;
bool sharing=false;
struct Change{
    uint32_t addr;
    bool enable;
    SemaphoreHandle_t complete;
    bool success;
};
void setNat(void* data){
    Change* cmd=static_cast<Change*>(data);
    if(!cmd->enable || ESP.getMaxAllocHeap()>=24576){
        ip_napt_enable(cmd->addr,cmd->enable?1:0);
        for(auto iface=netif_list;iface;iface=iface->next){
            if(ip_2_ip4(&iface->ip_addr)->addr==cmd->addr){
                cmd->success=bool(iface->napt)==cmd->enable;
                break;
            }
        }
    }
    xSemaphoreGive(cmd->complete);
}
bool nat(bool enable){
    Change req{uint32_t(routerAddress),enable,xSemaphoreCreateBinary(),false};
    if(!req.complete)return false;
    if(tcpip_callback(setNat,&req)==ERR_OK)xSemaphoreTake(req.complete,portMAX_DELAY);
    vSemaphoreDelete(req.complete);
    return req.success;
}
bool startForwarding(){
    esp_netif_t *ap=esp_netif_get_handle_from_ifkey("WIFI_AP_DEF");
    esp_netif_t *sta=esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
    esp_netif_dns_info_t dns{};
    dhcps_offer_t offer=OFFER_DNS;
    if(!sta||!ap||esp_netif_get_dns_info(sta,ESP_NETIF_DNS_MAIN,&dns)!=ESP_OK||
       dns.ip.type!=ESP_IPADDR_TYPE_V4||dns.ip.u_addr.ip4.addr==0)return false;
    esp_err_t stopped=esp_netif_dhcps_stop(ap);
    return (stopped==ESP_OK||stopped==ESP_ERR_ESP_NETIF_DHCP_ALREADY_STOPPED)&&
        esp_netif_dhcps_option(ap,ESP_NETIF_OP_SET,ESP_NETIF_DOMAIN_NAME_SERVER,&offer,sizeof offer)==ESP_OK&&
        esp_netif_set_dns_info(ap,ESP_NETIF_DNS_MAIN,&dns)==ESP_OK&&
        esp_netif_dhcps_start(ap)==ESP_OK&&nat(true);
}
}

extern "C" int ami_router(const uint8_t* pass,size_t len){
    if(!pass){
        if(!sharing)return 0;
        if(!nat(false))return -3;
        if(!WiFi.enableAP(false))return -3;
        sharing=false;
        return 0;
    }
    if(sharing||WiFi.getMode()!=WIFI_STA||!WiFi.isConnected()||len<12||len>63)return -6;
    uint32_t mask=uint32_t(WiFi.subnetMask());
    uint32_t local=uint32_t(WiFi.localIP());
    if(!mask||!local)return -6;
    routerAddress=IPAddress(192,168,48,1);
    if(((uint32_t(routerAddress)^local)&mask)==0)routerAddress=IPAddress(172,27,48,1);
    if(((uint32_t(routerAddress)^local)&mask)==0)return -6;
    char password[64]={};
    memcpy(password,pass,len);
    WiFi.persistent(false);
    bool ok=WiFi.softAP("AccessiMind-Router",password,1,false,3);
    memset(password,0,sizeof password);
    if(!ok||!WiFi.softAPConfig(routerAddress,routerAddress,IPAddress(255,255,255,0))||!startForwarding()){
        WiFi.enableAP(false);
        return -3;
    }
    sharing=true;
    return 0;
}
#else
#ifdef AMI_REQUIRE_ROUTER
#error "ESP-IDF IPv4 forwarding and NAPT are required by this build."
#endif
// Stock Arduino archives lack IPv4 forwarding; never present an AP as a working router.
extern "C" int ami_router(const uint8_t*,size_t){return -7;}
#endif
