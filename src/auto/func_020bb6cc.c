/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129724[];
s32 func_020bb638();
s32 func_020be894();
s32 func_020bb670();

s32 func_020bb6cc(u8 *p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)data_02129724 + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 t1 = ((u32)((*(u8 *)((u8 *)t0 + 0x8) + 0xf6) << 0x18) >> 0x18);
        if ((u32)t1 <= (u32)1) {
            s32 t2 = func_020bb638(p0, t0, t1);
            return t2;
        }
        s32 t3 = *(u8 *)((u8 *)t0 + 0x9);
        if (t3 != 0) {
            s32 t4 = func_020be894(p0, t0, t3);
            return t4;
        }
        s32 t5 = func_020bb670();
        return t5;
    }
    *(u32 *)p0 = 0;
    return 0;
}

#pragma thumb reset
