/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114d7c[];

void func_0204d350(s32 p0, u8 *p1) {
    s32 v0 = 1;
    if (*(u32 *)*(u32 *)((u8 *)p1 + 0xc) == 0) {
        v0 = 0;
    }
    *(u8 *)((u8 *)*(u32 *)data_02114d7c + 0x34d) = v0;
}

#pragma thumb reset
