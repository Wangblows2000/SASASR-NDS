/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d4244();

void func_02040a78(u8 *p0) {
    s32 t0 = *(u16 *)p0;
    if (t0 != 6) {
        if (t0 != 0) {
            if (t0 == 5) {
                *(u16 *)p0 = 0;
                return;
            }
            *(u16 *)p0 = 6;
            func_020d4244(p0, 6);
        }
    }
}

#pragma thumb reset
