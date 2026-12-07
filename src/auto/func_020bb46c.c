/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129724[];
s32 func_020d5174();

void func_020bb46c(void) {
    s32 t0 = *(u32 *)((u8 *)data_02129724 + 0x4);
    s32 t1 = *(u32 *)(*(u32 *)((u8 *)data_02129724 + 0x4) + 0xa4);
    if (t1 != 0) {
        *(u32 *)t1 = t0;
        *(u8 *)((u8 *)t1 + 0x8) = 0;
        *(u32 *)((u8 *)t1 + 0x50) = 0;
        func_020d5174((t1 + 0x70), 0, 0x30);
        *(u32 *)((u8 *)t1 + 0x6c) = 0;
        *(u32 *)((u8 *)t1 + 0x44) = 0;
        *(u8 *)(t1 + 0x33) = 0;
    }
}

#pragma thumb reset
