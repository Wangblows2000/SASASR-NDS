/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020b5490();
s32 func_020b5db8();
s32 func_020b5d94();
s32 func_020d8410();

s32 func_020b5d60(void) {
    s32 t0 = func_020d83fc();
    s32 t1 = func_020b5490();
    s32 v2 = 0;
    if (t1 != 0) {
        s32 t3 = *(u8 *)((u8 *)t1 + 0x12de);
        s32 v4 = v2;
        if (t3 == 9) {
            func_020b5db8(t3, 0x12de);
            s32 t5 = func_020b5d94();
            v4 = t5;
        }
        v2 = v4;
    }
    func_020d8410(t0);
    return v2;
}

#pragma thumb reset
