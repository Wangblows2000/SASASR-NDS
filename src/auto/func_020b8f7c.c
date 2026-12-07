/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121dd8[];

void func_020b8f7c(s32 p0) {
    *(u32 *)((u8 *)data_02121dd8 + 0x48) = p0;
}

#pragma thumb reset
