/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064a90();

void func_02055aa8(s32 p0, u8 *p1) {
    func_02064a90(data_02118c0c, *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4), ((u32)(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8) << 0x18) >> 0x18));
}

#pragma thumb reset
