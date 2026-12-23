#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 kind;
    u16 f4;
    u16 f6;
    u16 code;
    u16 fa;
    u16 fc;
    u16 fe;
} W68Ev;

W68Ctx *WCMi_GetSystemWork(void);
void WcmSetPhase(int s);
void WcmWmReset(void);
void WcmNotify(int err, void *p, int code, int line);
int WM_StartDCF(void (*cb)(void), void *buf, u32 len);
void WcmWmcbStartDCF(void);

void WcmWmcbConnect(W68Ev *e) {
    W68Ctx *c = WCMi_GetSystemWork();
    switch (e->kind) {
    case 0:
        switch (e->code) {
        case 8:
        case 9:
            switch (c->state) {
            case 10:
                c->f22e8 = 0;
            case 8:
                WcmSetPhase(0xc);
                break;
            case 9:
                c->f22e8 = 0;
                c->f12da = 6;
            case 12:
                WcmWmReset();
                break;
            case 11:
                break;
            }
            break;
        case 7:
            if (c->state == 12) {
                WcmSetPhase(8);
                WcmWmReset();
                break;
            }
            if (e->fa >= 1 && e->fa <= 0x7d7) {
                c->f22e8 = e->fa;
                switch (WM_StartDCF(WcmWmcbStartDCF, c->f600, 0x620)) {
                case 2:
                    break;
                case 8:
                    WcmSetPhase(0xc);
                    WcmNotify(1, c->f12e0, 0, 0x430);
                    break;
                case 3:
                default:
                    WcmSetPhase(0xb);
                    WcmNotify(7, c->f12e0, 0, 0x439);
                    break;
                }
            } else {
                WcmWmReset();
            }
            break;
        case 6:
        case 0x1a:
            break;
        case 0:
        default:
            WcmSetPhase(0xb);
            WcmNotify(7, c->f12e0, e->code, 0x447);
            break;
        }
        break;
    case 1:
        c->f22ea = e->fe;
    case 6:
    case 11:
    case 12:
        WcmSetPhase(8);
        WcmWmReset();
        break;
    case 2:
    case 3:
    default:
        WcmSetPhase(0xb);
        WcmNotify(7, c->f12e0, 0, 0x45e);
        break;
    }
}

#pragma thumb reset
