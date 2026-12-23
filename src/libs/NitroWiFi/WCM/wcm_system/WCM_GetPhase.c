/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 wcmw[];
s32 OS_RestoreInterrupts();

s32 WCM_GetPhase(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)wcmw + 0x4);
    s32 v2 = (s32)wcmw;
    s32 v3 = 0;
    if (t1 != 0) {
        v2 = 0x12de;
        v3 = *(u8 *)((u8 *)t1 + 0x12de);
    }
    OS_RestoreInterrupts(t0, v2, t1);
    return v3;
}

#pragma thumb reset
