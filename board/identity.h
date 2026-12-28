#pragma once
#include <mbedtls/x509_crt.h>
#include <mbedtls/oid.h>
#include <mbedtls/sha256.h>
namespace identity {
String cert,key,ip,fingerprint;
std::atomic<bool> finished{false};
bool ok;
int randomBytes(void*,unsigned char* dest,size_t n){
    esp_fill_random(dest,n);return 0;
}
bool generate(){
    mbedtls_pk_context pk;
    mbedtls_pk_init(&pk);
    mbedtls_x509write_cert crt;
    mbedtls_x509write_crt_init(&crt);
    mbedtls_mpi serial;
    mbedtls_mpi_init(&serial);
    IPAddress a;a.fromString(ip);
    constexpr size_t shortLen=sizeof(panelName::host)-1,localLen=sizeof(panelName::local)-1;
    unsigned char san[12+shortLen+localLen]={0x30,10+shortLen+localLen,0x87,4,a[0],a[1],a[2],a[3],0x82,shortLen};
    memcpy(san+10,panelName::host,shortLen);
    san[10+shortLen]=0x82;san[11+shortLen]=localLen;
    memcpy(san+12+shortLen,panelName::local,localLen);
    unsigned char pem[1400]={};
    mbedtls_x509write_crt_set_version(&crt,MBEDTLS_X509_CRT_VERSION_3);
    mbedtls_x509write_crt_set_md_alg(&crt,MBEDTLS_MD_SHA256);
    mbedtls_x509write_crt_set_subject_key(&crt,&pk);
    mbedtls_x509write_crt_set_issuer_key(&crt,&pk);
    bool good=!mbedtls_pk_setup(&pk,mbedtls_pk_info_from_type(MBEDTLS_PK_ECKEY))&&
        !mbedtls_ecp_gen_key(MBEDTLS_ECP_DP_SECP256R1,mbedtls_pk_ec(pk),randomBytes,nullptr)&&
        !mbedtls_mpi_fill_random(&serial,16,randomBytes,nullptr)&&
        !mbedtls_x509write_crt_set_serial(&crt,&serial)&&
        !mbedtls_x509write_crt_set_subject_name(&crt,"CN=AccessiMind")&&
        !mbedtls_x509write_crt_set_issuer_name(&crt,"CN=AccessiMind")&&
        !mbedtls_x509write_crt_set_validity(&crt,"20250101000000","20350101000000")&&
        !mbedtls_x509write_crt_set_extension(&crt,MBEDTLS_OID_SUBJECT_ALT_NAME,
            MBEDTLS_OID_SIZE(MBEDTLS_OID_SUBJECT_ALT_NAME),0,san,sizeof san)&&
        !mbedtls_x509write_crt_pem(&crt,pem,sizeof pem,randomBytes,nullptr);
    if(good){
        cert=(char*)pem;
        good=!mbedtls_pk_write_key_pem(&pk,pem,sizeof pem);
        if(good)key=(char*)pem;
    }
    mbedtls_pk_free(&pk);mbedtls_mpi_free(&serial);mbedtls_x509write_crt_free(&crt);
    return good&&cert.length()&&key.length();
}
bool prepare(bool persist){
    JsonDocument d;
    if(persist&&nv.isKey("panel-tls")&&!deserializeJson(d,nv.getString("panel-tls",""))&&d["ip"]==ip&&d["dns"]==panelName::local){
        cert=d["cert"].as<String>();key=d["key"].as<String>();
    }else{
        if(!generate())return false;
        if(persist){
            d.clear();d["dns"]=panelName::local;d["ip"]=ip;d["cert"]=cert;d["key"]=key;
            String data;
            if(!d.overflowed()&&serializeJson(d,data)==measureJson(d))nv.putString("panel-tls",data);
        }
    }
    mbedtls_x509_crt parsed;
    mbedtls_x509_crt_init(&parsed);
    uint8_t digest[32];
    bool good=!mbedtls_x509_crt_parse(&parsed,(const uint8_t*)cert.c_str(),cert.length()+1)&&
        !mbedtls_sha256_ret(parsed.raw.p,parsed.raw.len,digest,0);
    mbedtls_x509_crt_free(&parsed);
    if(good)for(auto b:digest){char h[3];snprintf(h,sizeof h,"%02X",b);fingerprint+=h;}
    return good&&fingerprint.length()==64;
}
void worker(void* p){
    ok=prepare(p!=nullptr);
    finished.store(true);
    vTaskDelete(nullptr);
}
bool ensure(const String& address,bool persist){
    if(ip==address&&ok)return true;
    ip=address;ok=false;fingerprint="";cert="";key="";
    finished.store(false);
    if(xTaskCreate(worker,"panel-cert",16384,persist?&ok:nullptr,1,nullptr)!=pdPASS)return false;
    while(!finished.load())delay(2);
    return ok;
}
}
