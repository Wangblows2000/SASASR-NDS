/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121c4c[];

void func_020b8d00(s32 p0) {
    if ((s32)p0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)data_02121c4c + 0x4))(0, ((u8 *)p0 + -0x4), *(u32 *)((u8 *)p0 + -0x4));
    }
}

#pragma thumb reset
