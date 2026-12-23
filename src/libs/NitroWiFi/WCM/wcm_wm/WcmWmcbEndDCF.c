#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 kind;
} W68Ev2;

W68Ctx *WCMi_GetSystemWork(void);
void WcmSetPhase(int s);
void WcmWmReset(void);
void WcmNotify(int err, void *p, int code, int line);
int WM_Disconnect(void (*cb)(void), int x);
void WcmWmcbDisconnect(void);

void WcmWmcbEndDCF(W68Ev2 *e) {
    W68Ctx *c = WCMi_GetSystemWork();
    switch (e->kind) {
    case 0:
        if (c->state == 12) {
            WcmSetPhase(0xa);
            WcmWmReset();
            break;
        }
        switch (WM_Disconnect(WcmWmcbDisconnect, 0)) {
        case 2:
            break;
        case 8:
            WcmSetPhase(0xc);
            WcmNotify(1, c->f12e0, 0, 0x4fa);
            break;
        case 3:
            WcmSetPhase(0xa);
            WcmWmReset();
            break;
        default:
            WcmSetPhase(0xb);
            WcmNotify(7, c->f12e0, 0, 0x506);
            break;
        }
        break;
    case 1:
    case 3:
        WcmSetPhase(0xa);
        WcmWmReset();
        break;
    case 2:
    case 4:
    default:
        WcmSetPhase(0xb);
        WcmNotify(7, c->f12e0, 0, 0x519);
        break;
    }
}

#pragma thumb reset
