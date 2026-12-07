/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129724[];

void func_020bb4b8(s32 p0) {
    *(u32 *)((u8 *)p0 + 0xa4) = *(u32 *)(*(u32 *)((u8 *)data_02129724 + 0x4) + 0xa4);
}

#pragma thumb reset
