/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c120c();
s32 func_020c2878();

void func_0203d488(u8 *p0) {
    func_020c120c(*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x4) + 0x10), ((u32)(*(u32 *)((u8 *)p0 + 0x30) << 0x10) >> 0x10));
    func_020c2878();
}

#pragma thumb reset
