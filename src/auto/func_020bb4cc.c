/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129724[];

void func_020bb4cc(s32 p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)data_02129724 + 0x4) + 0xa4);
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x44) = p0;
    }
}

#pragma thumb reset
