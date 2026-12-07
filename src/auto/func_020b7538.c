/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020b7584();
s32 func_020b6fb4();
s32 func_020b7088();

s32 func_020b7538(s32 p0) {
    s32 t0 = func_020b6fb4((u32)func_020b7584, p0, *(s8 *)((u8 *)p0 + 0xae));
    if (t0 == 0) {
        return -33;
    }
    *(u16 *)((u8 *)t0 + 0x10) = *(u16 *)((u8 *)p0 + 0xb0);
    *(u16 *)((u8 *)t0 + 0x12) = *(u16 *)((u8 *)p0 + 0xb2);
    *(u32 *)((u8 *)t0 + 0x14) = *(u32 *)((u8 *)p0 + 0xb4);
    s32 t1 = (*(s16 *)((u8 *)p0 + 0xac) | 2);
    *(u16 *)((u8 *)p0 + 0xac) = t1;
    s32 t2 = func_020b7088(p0, t0, t1);
    return t2;
}

#pragma thumb reset
