/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120d60[];

void func_0209c68c(s32 p0, s32 p1) {
    ((s32 (*)())*(u32 *)((u8 *)data_02120d60 + 0x10))(p0, p1, *(u32 *)((u8 *)data_02120d60 + 0x10));
}

#pragma thumb reset
