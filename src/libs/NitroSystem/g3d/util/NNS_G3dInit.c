/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G3X_Init();
s32 NNS_G3dGlbInit();

void NNS_G3dInit(void) {
    G3X_Init();
    NNS_G3dGlbInit();
    *(volatile u32 *)0x4000600 = (0x80000000 | (*(volatile u32 *)0x4000600 & 0x3fffffff));
}

#pragma thumb reset
