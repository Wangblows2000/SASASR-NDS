// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 sRakuRaku[];
s32 WCM_CleanupAsync();
s32 OS_RestoreInterrupts();
s32 RakuRaku_WcmReturnToIdle();

s32 RakuRaku_WcmCleanup(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)sRakuRaku + 0x2c);
    if (t1 == 3) {
        s32 t2 = WCM_CleanupAsync(t1);
        if (t2 != 3) {
            OS_RestoreInterrupts(t0);
            return 0;
        }
        *(u32 *)((u8 *)sRakuRaku + 0x2c) = 2;
        OS_RestoreInterrupts(t0, 2);
        return 1;
    }
    s32 t3 = RakuRaku_WcmReturnToIdle(t1);
    if (t3 == 1) {
        *(u32 *)((u8 *)sRakuRaku + 0x2c) = 2;
        OS_RestoreInterrupts(t0, 2);
        return 1;
    }
    OS_RestoreInterrupts(t0);
    return 0;
}

#pragma thumb reset
