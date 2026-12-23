/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGXState[];
s32 func_020d00b8();

void GX_GetSizeOfSubBG(void) {
    func_020d00b8(*(u16 *)((u8 *)gGXState + 0x12));
}

#pragma thumb reset
