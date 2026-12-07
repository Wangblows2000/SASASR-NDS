/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c1340();

s32 func_0203feb0(u8 *p0, s32 p1) {
    *(u32 *)p0 = 0;
    func_020c1340(p1, p0);
    return (s32)p0;
}

#pragma thumb reset
