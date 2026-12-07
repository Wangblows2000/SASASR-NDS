/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0203fd70();

void func_0203fab8(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x68) == 1) {
        s32 t0 = *(u8 *)((u8 *)p0 + 0x60);
        if (t0 == 1) {
            func_0203fd70(p0, t0);
            *(u8 *)((u8 *)p0 + 0x60) = 0;
        }
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x68);
    if (t1 != 0) {
        *(u32 *)((u8 *)p0 + 0x68) = (t1 - 0x1);
    }
}

#pragma thumb reset
