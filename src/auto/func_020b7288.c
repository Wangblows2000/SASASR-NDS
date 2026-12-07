/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b8780();

s32 func_020b7288(u8 *p0) {
    s32 t0 = func_020b8780((*(u8 *)((u8 *)p0 + 0x3) << 2));
    s32 t1 = func_020b8780(*(u16 *)p0);
    return (t0 + t1);
}

#pragma thumb reset
