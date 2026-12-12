#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

extern const u8 data_020fe0ec[6];
extern const u8 data_020fe0f4[0x20];

W68Ctx *func_020b5490(void);
void func_020b53d8(void *cb);
int func_020b5570(int x);
u16 func_020de938(void);
void func_020d5208(const void *src, void *dst, int n);

void func_020b6bfc(const u8 *bssid, const u8 *ssid, void *cb) {
    W68Ctx *c = func_020b5490();
    u16 ch;
    int i;
    func_020b53d8(cb);
    c->f22a0 = c->f600;
    c->f22a4 = 0x400;
    c->f22a6 = (1 << func_020b5570(0)) >> 1;
    ch = c->f12d8;
    if (ch == 0) {
        ch = func_020de938();
    }
    c->f22a8 = ch;
    c->f22b0 = (c->f12d4 & 0x300000) != 0x300000;
    if (bssid == 0) {
        func_020d5208(data_020fe0ec, c->bssid, 6);
    } else {
        func_020d5208(bssid, c->bssid, 6);
    }
    if (ssid == 0 || ssid == data_020fe0f4) {
        func_020d5208(data_020fe0f4, c->ssid, 0x20);
        c->ssidlen = 0;
    } else {
        func_020d5208(ssid, c->ssid, 0x20);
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
