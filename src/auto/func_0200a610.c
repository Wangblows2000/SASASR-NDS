/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0200a6bc();

void func_0200a610(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        func_0200a6bc(p0, ((u8 *)p0 + 0x4c), 6);
        func_0200a6bc(p0, ((u8 *)p0 + 0x34), 6);
        func_0200a6bc(p0, ((u8 *)p0 + 0x8), 0xb);
    }
}

#pragma thumb reset
