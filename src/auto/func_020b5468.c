/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b5490();
s32 func_020b61c8();

s32 func_020b5468(void) {
    s32 t0 = func_020b5490();
    s32 t1 = *(u8 *)((u8 *)t0 + 0x12de);
    if ((u32)t1 >= (u32)3) {
        if ((u32)t1 <= (u32)0xa) {
            s32 t2 = *(u8 *)((u8 *)t0 + 0x12df);
            if (t2 == 1) {
                s32 t3 = func_020b61c8(t2);
                return t3;
            }
        }
    }
    return 0;
}

#pragma thumb reset
