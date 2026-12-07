/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129724[];

void func_020bb410(void) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)data_02129724 + 0x4) + 0xa4);
    if (t0 != 0) {
        *(u8 *)((u8 *)t0 + 0x8) = 0xa;
        *(u32 *)((u8 *)t0 + 0x50) = 0;
    }
}

#pragma thumb reset
