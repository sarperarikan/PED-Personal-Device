#pragma once
// Accessed only by the serialized Bluedroid callbacks. Each peer has separate
// report and boot subscriptions. Only restore after secure authentication.
class HidSubscriptions {
    BLE2902 *channels[2]{};
    Preferences prefs;
    char key[13]{};
    uint8_t flags=0, written=0;
    bool storage=false;
    void save(){
        if(storage && key[0] && prefs.getUChar(key,255)!=flags)
            prefs.putUChar(key,flags);
    }
public:
    void setup(BLE2902 *report,BLE2902 *boot){
        channels[0]=report;
        channels[1]=boot;
        storage=prefs.begin("hidNotify",false);
    }
    void reset(){
        key[0]=0;
        flags=written=0;
        for(auto ch:channels)if(ch)ch->setNotifications(false);
    }
    void secure(const uint8_t *peer,bool fresh,bool bonded=true){
        for(unsigned i=0;i<6;++i)snprintf(key+2*i,3,"%02x",unsigned(peer[i]));
        // Older firmware kept no CCCD. A bonded HID host may reconnect
        // without rewriting it. Migrate only report input, never boot input,
        // and never override an explicit disable or a new pairing.
        const bool legacy=storage&&bonded&&!fresh&&!written&&!prefs.isKey(key);
        const uint8_t prior=legacy?1:(storage&&bonded&&!fresh?prefs.getUChar(key,0):0);
        flags=(flags & written) | (prior & ~written & 3);
        for(unsigned i=0;i<2;++i)channels[i]->setNotifications((flags & (1u<<i))!=0);
        if(legacy || fresh || written)save();
    }
    void change(unsigned i,bool enabled){
        uint8_t mask=1u<<i;
        written|=mask;
        if(enabled)flags|=mask;else flags&=~mask;
        save();
    }
};
