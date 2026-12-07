/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113e60[];

void func_020e1234(s32 p0, s32 p1) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)((u8 *)data_02113e60 + 0x8) + 0x4))(p0, p1, *(u32 *)((u8 *)*(u32 *)((u8 *)data_02113e60 + 0x8) + 0x4));
}

#pragma thumb reset
