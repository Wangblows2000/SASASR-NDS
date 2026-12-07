/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206f1cc();
s32 func_02072f30();
s32 func_0206f318();
s32 func_02072f58();
s32 func_02072e60();
extern u8 data_02121e24[];

s32 func_02070ee4(s32 p0) {
    s32 t0 = func_0206f1cc(1);
    s32 t1 = func_02072f30();
    if (t1 != 0) {
        s32 t2 = func_0206f318(*(u8 *)((u8 *)p0 + 0xd0d));
        s32 t3 = *(u8 *)((u8 *)t0 + 0x15);
        if (t3 == t2) {
            s32 t4 = func_02072f58(t2, t3);
            *(u32 *)((u8 *)t0 + 0x10) = t4;
        }
        func_02072e60();
        if (t1 != 0xb) {
            *(u8 *)((u8 *)((s32)p0 + (*(u8 *)((u8 *)p0 + 0xd13) << 2)) + 0x444) = 1;
            s32 t5 = *(u8 *)((u8 *)t0 + 0xb);
            if (*(u32 *)data_02121e24 == 4) {
                *(u8 *)((u8 *)t0 + 0xb) = (0x10 | (t5 & ~0xf0));
            } else {
                *(u8 *)((u8 *)t0 + 0xb) = (t5 & ~0xf0);
            }
            return 0xb;
        }
        return 0xf;
    }
    return 0xe;
}

#pragma thumb reset
