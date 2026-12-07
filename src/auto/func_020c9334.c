/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c7804();
s32 func_020d5208();

s32 func_020c9334(s32 p0, s32 p1) {
    s32 t0 = func_020c7804(p1);
    *(u32 *)((u8 *)p0 + 0xac) = t0;
    func_020d5208(t0, ((u8 *)p0 + 0xb0), 0x40);
    return 1;
}

#pragma thumb reset
