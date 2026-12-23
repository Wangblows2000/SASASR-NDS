#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

extern const u8 WCM_Bssid_Any[6];
extern const u8 WCM_Essid_Any[0x20];

W68Ctx *WCMi_GetSystemWork(void);
void WCM_UpdateOption(void *cb);
int WcmGetNextScanChannel(int x);
u16 WM_GetDispersionScanPeriod(void);
void MI_CpuCopy8(const void *src, void *dst, int n);

void WcmEditScanExParam(const u8 *bssid, const u8 *ssid, void *cb) {
    W68Ctx *c = WCMi_GetSystemWork();
    u16 ch;
    int i;
    WCM_UpdateOption(cb);
    c->f22a0 = c->f600;
    c->f22a4 = 0x400;
    c->f22a6 = (1 << WcmGetNextScanChannel(0)) >> 1;
    ch = c->f12d8;
    if (ch == 0) {
        ch = WM_GetDispersionScanPeriod();
    }
    c->f22a8 = ch;
    c->f22b0 = (c->f12d4 & 0x300000) != 0x300000;
    if (bssid == 0) {
        MI_CpuCopy8(WCM_Bssid_Any, c->bssid, 6);
    } else {
        MI_CpuCopy8(bssid, c->bssid, 6);
    }
    if (ssid == 0 || ssid == WCM_Essid_Any) {
        MI_CpuCopy8(WCM_Essid_Any, c->ssid, 0x20);
        c->ssidlen = 0;
    } else {
        MI_CpuCopy8(ssid, c->ssid, 0x20);
        for (i = 0; i < 0x20; i++) {
            if (ssid[i] == 0) {
                break;
            }
        }
        c->ssidlen = i;
    }
    c->f22e4 = 0;
}

#pragma thumb reset
