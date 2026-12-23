#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 kind;
} UnkEv_020b6a0c;

W68Ctx *WCMi_GetSystemWork(void);
void WcmSetPhase(int s);
void WcmNotify(int err, void *p, int code, int line);
int WM_StartConnectEx(void (*cb)(void *), void *buf, int a, int b, u16 c);
int WM_PowerOff(void (*cb)(void *));
void WcmWmcbConnect(void *e);
void WcmWmcbCommon(void *e);

#define F1310(c) (*(u16 *)((c)->f12e0 + 0x30))

void WcmWcmbReset(UnkEv_020b6a0c *e) {
    W68Ctx *c;
    int r;
    u16 code;
    u32 v;

    c = WCMi_GetSystemWork();
    if (e->kind == 0) {
    c->f12dd = 0;
    c->f22e8 = 0;
    switch (c->state) {
    case 5:
    case 6:
        WcmSetPhase(3);
        WcmNotify(1, NULL, 0, 0x53c);
        return;
    case 7:
        WcmSetPhase(3);
        WcmNotify(0, NULL, 0, 0x542);
        return;
    case 8:
        code = c->f22ea;
        c->f22ea = 0;
        if (code == 0x12 && (F1310(c) & 0x24) != 0x24) {
            F1310(c) |= 0x24;
            v = c->f12d4;
            r = WM_StartConnectEx(WcmWmcbConnect, c->f12e0, 0, (v & 0x30000) == 0x30000 ? 0 : 1, (v & 0xc0000) == 0xc0000 ? 1 : 0);
            switch (r) {
            case 2:
                return;
            case 8:
                WcmSetPhase(0xc);
                WcmNotify(1, c->f12e0, code, 0x563);
                return;
            case 3:
            default:
                WcmSetPhase(0xb);
                WcmNotify(7, c->f12e0, code, 0x56c);
                return;
            }
        }
        WcmSetPhase(3);
        WcmNotify(1, c->f12e0, code, 0x574);
        return;
    case 9:
    case 12:
        WcmSetPhase(3);
        WcmNotify(0, c->f12e0, 1, 0x57c);
        return;
    case 10:
        WcmSetPhase(3);
        WcmNotify(0, c->f12e0, 0, 0x583);
        return;
    case 13:
        r = WM_PowerOff(WcmWmcbCommon);
        switch (r) {
        case 2:
            return;
        case 8:
            WcmSetPhase(0xc);
            WcmNotify(1, NULL, 0, 0x591);
            return;
        case 3:
        default:
            WcmSetPhase(0xb);
            WcmNotify(7, NULL, 0, 0x59a);
            return;
        }
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 11:
    default:
        WcmSetPhase(0xb);
        WcmNotify(7, NULL, c->state, 0x5a0);
        return;
    }
    } else {
        WcmSetPhase(0xb);
        WcmNotify(7, NULL, 0, 0x5a7);
    }
}

#pragma thumb reset
