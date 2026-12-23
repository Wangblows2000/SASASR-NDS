#include <nitro/types.h>
#include <w24/mod.h>

#pragma thumb on

extern char data_0210c154[];
extern char data_0210c160[];
extern char data_0210c168[];
extern char data_0210c170[];
extern char data_0210c178[];
extern char data_0210c17c[];
extern char data_0210c184[];
extern u8 sWiFiInfo_dwc_auth[];
extern u32 gIsHotspotRedirected_dwc_netcheck;
u32 strlen(const char *s);
u32 wcslen(const u16 *s);
s32 DWC_Http_Add_PostBase64Item(void *a, const char *key, const void *val, u32 len);
BOOL DWCi_Auth_MakeConsoleInfo(u8 *buf, u8 *src);
BOOL DWCi_Auth_AddConsoleItems(void *a, u8 *buf, u32 v);

s32 DWCi_Auth_AddLoginItems(void *a, const char *b, const u16 *c) {
    u8 buf[0x94];

    if (*(u64 *)((u8 *)&sAuth_dwc_auth + 0xc) == 0) {
        if (DWC_Http_Add_PostBase64Item(a, data_0210c160, data_0210c154, strlen(data_0210c154))) {
            return 8;
        }
    } else {
        if (DWC_Http_Add_PostBase64Item(a, data_0210c160, data_0210c168, strlen(data_0210c168))) {
            return 8;
        }
        if (DWC_Http_Add_PostBase64Item(a, data_0210c170, b, strlen(b))) {
            return 8;
        }
    }
    if (!DWCi_Auth_MakeConsoleInfo(buf, sWiFiInfo_dwc_auth)) {
        return 5;
    }
    if (!DWCi_Auth_AddConsoleItems(a, buf, gIsHotspotRedirected_dwc_netcheck)) {
        return 8;
    }
    if (sAuth_dwc_auth.f0 == 1) {
        if (DWC_Http_Add_PostBase64Item(a, data_0210c17c, data_0210c178, strlen(data_0210c178))) {
            return 8;
        }
    }
    if (wcslen(c) != 0) {
        if (DWC_Http_Add_PostBase64Item(a, data_0210c184, c, wcslen(c) * 2)) {
            return 8;
        }
    }
    return 0;
}

#pragma thumb reset
