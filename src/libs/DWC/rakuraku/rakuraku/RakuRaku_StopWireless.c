// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/wmctx.h>

#pragma thumb on

extern W25WmCtx2 sRakuRaku;

BOOL RakuRaku_WcmCleanup(void);
s32 RakuRaku_PopMessage(void);
void OS_Sleep(s32 ms);

BOOL RakuRaku_StopWireless(void) {
    s32 more = 1;
    s32 ev;
    if (RakuRaku_WcmCleanup()) {
        do {
            OS_Sleep(10);
            for (ev = RakuRaku_PopMessage(); ev != 0; ev = RakuRaku_PopMessage()) {
                switch (ev) {
                case 4:
                case 5:
                    break;
                case 20:
                    more = 0;
                    break;
                default:
                    more = 0;
                    break;
                }
            }
        } while (more != 0);
    }
    if (sRakuRaku.f54 != NULL) {
        sRakuRaku.fc(sRakuRaku.f54);
        sRakuRaku.f54 = NULL;
    }
    return TRUE;
}

#pragma thumb reset
