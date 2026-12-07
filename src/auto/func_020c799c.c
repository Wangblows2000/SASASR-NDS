/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c01fc();
s32 func_020c79c0();

s32 func_020c799c(u8 *p0, s32 p1) {
    func_020c01fc(((u8 *)p0 + 0x4), 0xc);
    *(u32 *)p0 = p1;
    s32 t0 = func_020c79c0(p0);
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
