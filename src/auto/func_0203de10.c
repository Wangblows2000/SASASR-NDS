/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c1ef8();

void func_0203de10(u8 *p0) {
    func_020c1ef8((*(u32 *)((u8 *)p0 + 0x44) + 0x8));
}

#pragma thumb reset
