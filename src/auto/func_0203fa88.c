/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0203fae4();

void func_0203fa88(u8 *p0) {
    if ((*(u32 *)((u8 *)p0 + 0x54) & 1) != 0) {
        if (*(u32 *)((u8 *)p0 + 0x68) == 0) {
            s32 t0 = *(u8 *)((u8 *)p0 + 0x60);
            if (t0 == 0) {
                func_0203fae4(p0, t0);
                *(u8 *)((u8 *)p0 + 0x60) = 1;
            }
        }
    }
    *(u32 *)((u8 *)p0 + 0x68) = (*(u32 *)((u8 *)p0 + 0x68) + 0x1);
}

#pragma thumb reset
