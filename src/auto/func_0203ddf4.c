/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c28c0();

void func_0203ddf4(u8 *p0) {
    func_020c28c0((*(u32 *)((u8 *)p0 + 0x44) + 0x8));
}

#pragma thumb reset
