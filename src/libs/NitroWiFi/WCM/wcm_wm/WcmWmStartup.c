#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

typedef struct { u32 a, b; } W68Tick;

W68Ctx *WCMi_GetSystemWork(void);
int WM_Init(void *p, u16 v);
void WcmSetPhase(int s);
BOOL WM_SetIndCallback(void (*cb)(void));
void OS_GetMacAddress(W68Tick *t);
void WCMi_SetCpsifMacAddress(W68Tick *t);
int WM_Enable(void (*cb)(void));
void WcmWmcbIndication(void);
void WcmWmcbCommon(void);

int WcmWmStartup(void) {
    W68Tick t;
    W68Ctx *c = WCMi_GetSystemWork();
    switch (WM_Init(c->f13a0, c->f12c0)) {
    case 3:
        WcmSetPhase(0xb);
        return 7;
    case 4:
        return 5;
    case 1:
    case 2:
    case 5:
    case 6:
    default:
        WcmSetPhase(0xb);
        return 7;
    case 0:
        break;
    }
    if (WM_SetIndCallback(WcmWmcbIndication)) {
        WcmSetPhase(0xb);
        return 7;
    }
    OS_GetMacAddress(&t);
    WCMi_SetCpsifMacAddress(&t);
    switch (WM_Enable(WcmWmcbCommon)) {
    case 2:
        WcmSetPhase(2);
        c->f12da = 1;
        break;
    case 8:
        WcmSetPhase(0xc);
        return 1;
    case 3:
    default:
        WcmSetPhase(0xb);
        return 7;
    }
    return 3;
}

#pragma thumb reset
