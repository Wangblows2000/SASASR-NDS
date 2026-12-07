/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ce4f4();

void func_0200b3ec(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        func_020ce4f4(0x4000050, 0, 0xf, ((s32)*(u32 *)((u8 *)p0 + 0x3c) >> 0xc), (0x10 - ((s32)*(u32 *)((u8 *)p0 + 0x3c) >> 0xc)));
    }
}

#pragma thumb reset
