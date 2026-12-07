/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206f1cc();
extern u8 data_0211bf5c[];

void func_0206f0dc(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_0206f1cc(1);
    if (t0 != 0) {
        s32 t1 = *(u8 *)((u8 *)t0 + 0x8);
        if ((*(u8 *)((u8 *)t0 + 0x8) & (s32)p0) != 0) {
            *(u8 *)((u8 *)t0 + 0x8) = (t1 & ((u32)(~(s32)p0 << 0x18) >> 0x18));
            ((s32 (*)())*(u32 *)((u8 *)t0 + 0x4))(1, p1, p2);
            if ((s32)p0 == 1) {
                *(u32 *)((u8 *)data_0211bf5c + 0xc) = 0;
            }
        }
    }
}

#pragma thumb reset
