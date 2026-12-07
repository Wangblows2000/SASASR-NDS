/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120d60[];

void func_0209c67c(s32 p0) {
    ((s32 (*)())*(u32 *)((u8 *)data_02120d60 + 0x8))(p0, *(u32 *)((u8 *)data_02120d60 + 0x8));
}

#pragma thumb reset
