/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020751c8();
s32 func_02074e40();
s32 func_02074da8();
s32 func_02074df0();

s32 func_02015864(s32 p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)0x40) {
        s32 t0 = func_020751c8(((s32)((u8 *)p0 + 0x40) + (0xc * (s32)p1)));
        if (t0 != 0) {
            s32 t1 = func_02074e40(((s32)((u8 *)p0 + 0x40) + (0xc * (s32)p1)));
            if (t1 == 3) {
                s32 t2 = func_02074da8(((s32)((u8 *)p0 + 0x40) + (0xc * (s32)p1)));
                if (t2 != 0) {
                    s32 t3 = func_02074df0(((s32)((u8 *)p0 + 0x40) + (0xc * (s32)p1)));
                    if (t3 == 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#pragma thumb reset
