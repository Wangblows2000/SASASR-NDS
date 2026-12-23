#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

typedef struct {
    u16 code;
    u16 kind;
} UnkEv_020b62a8;

W68Ctx *WCMi_GetSystemWork(void);
void WcmSetPhase(int s);
void WcmNotify(int err, void *p, int code, int line);
int WM_PowerOn(void (*cb)(void *));
int WM_Finish(void);
int WM_Disable(void (*cb)(void *));
int WM_SetBeaconIndication(void (*cb)(void *), int a);
int WM_SetWEPKeyEx(void (*cb)(void *), int type, int len, void *key);
int WM_StartConnectEx(void (*cb)(void *), void *buf, int a, int b, u16 c);
void WcmWmcbConnect(void *e);

#define ERRP(c) (*(s16 *)&(c)->f12da == 5 ? (void *)(c)->f12e0 : NULL)

void WcmWmcbCommon(UnkEv_020b62a8 *e) {
    W68Ctx *c;
    int r = 0x14;
    u32 v;

    c = WCMi_GetSystemWork();
    switch (e->kind) {
    case 0:
        switch (e->code) {
        case 3:
            r = WM_PowerOn((void (*)(void *))WcmWmcbCommon);
            break;
        case 4:
            switch (WM_Finish()) {
            case 0:
                WcmSetPhase(1);
                WcmNotify(0, NULL, 0, 0x2a4);
                return;
            case 4:
            default:
                WcmSetPhase(0xb);
                WcmNotify(7, NULL, 0, 0x2ad);
                return;
            }
        case 5:
            WcmSetPhase(3);
            WcmNotify(0, NULL, 0, 0x2b4);
            return;
        case 6:
            r = WM_Disable((void (*)(void *))WcmWmcbCommon);
            break;
        case 0x1d:
            r = WM_SetBeaconIndication((void (*)(void *))WcmWmcbCommon, 0);
            break;
        case 0x19:
            r = WM_SetWEPKeyEx((void (*)(void *))WcmWmcbCommon, c->keytype, c->keylen, c->key);
            break;
        case 0x27:
            v = c->f12d4;
            r = WM_StartConnectEx(WcmWmcbConnect, c->f12e0, 0, (v & 0x30000) == 0x30000 ? 0 : 1, (v & 0xc0000) == 0xc0000 ? 1 : 0);
            break;
        }
        switch (r) {
        case 2:
            break;
        case 8:
            WcmSetPhase(0xc);
            WcmNotify(1, ERRP(c), 0, 0x2f0);
            return;
        case 3:
        default:
            WcmSetPhase(0xb);
            WcmNotify(7, ERRP(c), 0, 0x2f9);
            return;
        }
        break;
    case 1:
        WcmSetPhase(0xc);
        WcmNotify(1, ERRP(c), 0, 0x31f);
        return;
    case 2:
    case 3:
    case 4:
    default:
        WcmSetPhase(0xb);
        WcmNotify(7, ERRP(c), 0, 0x329);
        break;
    }
}

#pragma thumb reset
