/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c1f34();
s32 func_020c1f0c();

void func_0203de54(u8 *p0, s32 p1) {
    func_020c1f34((*(u32 *)((u8 *)p0 + 0x44) + 0x8), 0);
    func_020c1f0c((*(u32 *)((u8 *)p0 + 0x44) + 0x8), ((u32)((s32)p1 << 0x10) >> 0x10));
}

#pragma thumb reset
