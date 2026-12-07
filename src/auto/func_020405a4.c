/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d86f4();
s32 func_02060ef0();

void func_020405a4(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        func_020d86f4(t0);
    }
    *(u8 *)((u8 *)p0 + 0x16) = p1;
    *(u32 *)((u8 *)p0 + 0x4) = 1;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    if ((s32)p1 == 0) {
        func_02060ef0(1, 0);
    }
}

#pragma thumb reset
