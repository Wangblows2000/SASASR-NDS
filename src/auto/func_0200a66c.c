/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0200a700();

void func_0200a66c(u8 *p0) {
    func_0200a700(p0, ((u8 *)p0 + 0x4c), 6);
    func_0200a700(p0, ((u8 *)p0 + 0x34), 6);
    func_0200a700(p0, ((u8 *)p0 + 0x8), 0xb);
    *(u8 *)((u8 *)p0 + 0x7) = 0;
}

#pragma thumb reset
