#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *WCMi_GetSystemWork(void);
void WcmSetPhase(int s);
void WcmWmReset(void);

void WcmWmcbIndication(u16 *m) {
    W39Ctx *ctx = WCMi_GetSystemWork();
    if (m[1] == 8 && m[2] == 0x16 && m[3] == 0x25) {
        switch (ctx->state) {
        case 8:
            WcmSetPhase(12);
            break;
        case 9:
        case 12:
            WcmWmReset();
            break;
        case 10:
            WcmSetPhase(12);
            break;
        case 11:
            break;
        }
    }
}

#pragma thumb reset
