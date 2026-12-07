/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211eb4c[];

void func_02075b54(s32 p0) {
    ((s32 (*)())*(u32 *)data_0211eb4c)(p0, *(u32 *)data_0211eb4c);
}

#pragma thumb reset
