// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/wmctx.h>

#pragma thumb on

extern W25WmCtx2 sRakuRaku;

BOOL RakuRaku_WcmDisconnect(void);
s32 RakuRaku_PopMessage(void);
void OS_Sleep(s32 ms);
void SOC_Cleanup(void);

void RakuRaku_DisconnectFromAp(void) {
    s32 more = 1;
    s32 ev;
    if (sRakuRaku.f20 != 0) {
        if (RakuRaku_WcmDisconnect()) {
            do {
                OS_Sleep(10);
                for (ev = RakuRaku_PopMessage(); ev != 0; ev = RakuRaku_PopMessage()) {
                    switch (ev) {
                    case 4:
                    case 5:
                        break;
                    case 14:
                        more = 0;
                        break;
                    default:
                        more = 0;
                        break;
                    }
                }
            } while (more != 0);
        }
        sRakuRaku.f20 = 0;
    }
    if (sRakuRaku.f24 != 0) {
        sRakuRaku.f24 = 0;
        SOC_Cleanup();
    }
}

#pragma thumb reset
