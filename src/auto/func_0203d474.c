/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0203e940();
s32 func_0203fab8();

void func_0203d474(u8 *p0) {
    func_0203e940(*(u32 *)((u8 *)p0 + 0xc));
    func_0203fab8(*(u32 *)((u8 *)p0 + 0x8));
}

#pragma thumb reset
