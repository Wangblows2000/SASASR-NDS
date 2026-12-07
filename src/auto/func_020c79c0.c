/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c088c();
s32 func_020c7990();
s32 func_020c0224();

s32 func_020c79c0(u8 *p0) {
    s32 t0 = func_020c088c(*(u32 *)p0, 0x14, 4);
    if (t0 == 0) {
        return 0;
    }
    func_020c7990(t0);
    func_020c0224(((u8 *)p0 + 0x4), t0);
    return 1;
}

#pragma thumb reset
