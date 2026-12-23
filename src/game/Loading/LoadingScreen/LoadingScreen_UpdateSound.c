/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sLoadingScreen[];
s32 NNS_SndMain();

void LoadingScreen_UpdateSound(void) {
    s32 t0 = *(u32 *)0x2fffc3c;
    if (t0 != *(u32 *)((u8 *)sLoadingScreen + 0x8)) {
        NNS_SndMain();
        *(u32 *)((u8 *)sLoadingScreen + 0x8) = t0;
    }
}

#pragma thumb reset
