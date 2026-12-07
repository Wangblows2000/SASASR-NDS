/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120d5c[];
s32 func_02091a40();

void func_0209a560(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)data_02120d5c + 0x70c);
    if (t0 != 0) {
        s32 t1 = func_02091a40(p0, t0);
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)data_02120d5c + 0x70c))(p1, t1, *(u32 *)((u8 *)*(u32 *)data_02120d5c + 0x71c));
    }
}

#pragma thumb reset
