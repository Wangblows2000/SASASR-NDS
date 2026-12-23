/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 s_managerState_[];

void NNS_GfdResetFrmPlttVramState(void) {
    *(u32 *)s_managerState_ = 0;
    *(u32 *)((u8 *)s_managerState_ + 0x4) = *(u32 *)((u8 *)s_managerState_ + 0x8);
}

#pragma thumb reset
