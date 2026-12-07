/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0200a6dc();

void func_0200a640(u8 *p0) {
    func_0200a6dc(p0, ((u8 *)p0 + 0x4c), 6);
    func_0200a6dc(p0, ((u8 *)p0 + 0x34), 6);
    func_0200a6dc(p0, ((u8 *)p0 + 0x8), 0xb);
    *(u8 *)((u8 *)p0 + 0x7) = 1;
}

#pragma thumb reset
