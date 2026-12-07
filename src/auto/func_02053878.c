/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118a08[];

void func_02053878(s32 p0, u8 *p1) {
    *(u32 *)data_02118a08 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    *(u32 *)((u8 *)data_02118a08 + 0x4) = 0x5d588b65;
    *(u32 *)((u8 *)data_02118a08 + 0x8) = 0x269ec3;
}

#pragma thumb reset
