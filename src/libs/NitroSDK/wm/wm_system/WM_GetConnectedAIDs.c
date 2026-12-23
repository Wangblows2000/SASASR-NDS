/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 sSystem_wm_system[];
s32 OS_RestoreInterrupts();

s32 WM_GetConnectedAIDs(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)sSystem_wm_system + 0x4);
    s32 v2 = (s32)sSystem_wm_system;
    s32 v3;
    if (t1 != 0) {
        v2 = 0x14c;
        v3 = *(u32 *)((u8 *)t1 + 0x14c);
    } else {
        v3 = 0;
    }
    OS_RestoreInterrupts(t0, v2, t1);
    return ((u32)(v3 << 0x10) >> 0x10);
}

#pragma thumb reset
