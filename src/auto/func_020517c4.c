/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020186a8();

void func_020517c4(s32 p0, u8 *p1) {
    func_020186a8(*(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0xc));
}

#pragma thumb reset
