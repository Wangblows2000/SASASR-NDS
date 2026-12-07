/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_01fffab8();
s32 func_020d6d60();

void func_020b5cd8(u8 *p0) {
    u32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 == (s32)(u32)func_01fffab8) {
        u32 t1 = *(u32 *)((u8 *)p0 + 0xc);
        *(u32 *)((u8 *)p0 + 0xc) = (t1 - 0x1);
        if ((t1 - 0x1) == 0) {
            *(u32 *)((u8 *)p0 + 0x8) = 0;
            func_020d6d60(p0, 0, t0);
        }
    }
}

#pragma thumb reset
