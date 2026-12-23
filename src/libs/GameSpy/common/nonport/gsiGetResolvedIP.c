/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsifree();

s32 gsiGetResolvedIP(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    gsifree();
    return t0;
}

#pragma thumb reset
