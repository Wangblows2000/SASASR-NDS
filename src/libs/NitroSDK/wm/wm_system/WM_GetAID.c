/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 sSystem_wm_system[];
s32 OS_RestoreInterrupts();

s32 WM_GetAID(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)sSystem_wm_system + 0x4);
    s32 v2 = (s32)sSystem_wm_system;
    s32 v3;
    if (t1 != 0) {
        v2 = 0x150;
        v3 = *(u16 *)((u8 *)t1 + 0x150);
    } else {
        v3 = 0;
    }
    OS_RestoreInterrupts(t0, v2, t1);
    return v3;
}

#pragma thumb reset
