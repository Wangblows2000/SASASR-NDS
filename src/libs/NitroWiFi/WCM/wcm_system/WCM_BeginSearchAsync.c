/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 wcmw[];
s32 OS_RestoreInterrupts();
s32 WcmWmBeginSearch();

s32 WCM_BeginSearchAsync(s32 p0, s32 p1, s32 p2) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)wcmw + 0x4);
    if (t1 == 0) {
        OS_RestoreInterrupts(t0, t1);
        return 1;
    }
    s32 v2 = (s32)p1;
    if (*(u8 *)((u8 *)t1 + 0x12df) == 1) {
        s32 t3 = WcmWmBeginSearch(p0, v2, p2);
        v2 = t3;
    } else {
        v2 = 7;
    }
    OS_RestoreInterrupts(t0);
    return v2;
}

#pragma thumb reset
