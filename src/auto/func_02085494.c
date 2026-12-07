/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208897c();
s32 func_020740ac();
s32 func_0207406c();

s32 func_02085494(void) {
    s32 t0 = func_0208897c();
    if (*(u8 *)(t0 + 0x40) == 0) {
        return 0;
    }
    if (*(u8 *)(t0 + 0xf6) == 0) {
        s32 t1 = func_020740ac((t0 + 0xc8));
        if (t1 == 0) {
            s32 t2 = func_020740ac((t0 + 0xcc));
            if (t2 == 0) {
                return 0;
            }
        }
    }
    if (*(u8 *)(t0 + 0xf5) == 0) {
        s32 t3 = func_020740ac((t0 + 0xc0));
        if (t3 == 0) {
            return 0;
        }
        s32 t4 = func_020740ac((t0 + 0xc4));
        if (t4 == 0) {
            return 0;
        }
        s32 t5 = func_0207406c((t0 + 0xc0), (t0 + 0xf0));
        if (t5 == 0) {
            return 0;
        }
    }
    return 1;
}

#pragma thumb reset
