/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209bd10();
s32 func_020b21b8();

void func_020b23c4(u8 *p0) {
    func_0209bd10(*(u32 *)((u8 *)p0 + 0x20));
    *(u32 *)((u8 *)p0 + 0x20) = -1;
    func_020b21b8(((u8 *)p0 + 0x14));
    func_020b21b8(((u8 *)p0 + 0x8));
}

#pragma thumb reset
