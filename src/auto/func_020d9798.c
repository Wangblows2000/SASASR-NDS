/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b640[];

void func_020d9798(s32 p0) {
    *(u8 *)((u8 *)((s32)data_0212b640 + ((s32)p0 * 0xc)) + 0x8) = (*(u8 *)((u8 *)((s32)data_0212b640 + ((s32)p0 * 0xc)) + 0x8) + 0x1);
}

#pragma thumb reset
