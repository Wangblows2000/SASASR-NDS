#include <nitro/types.h>
#include <w47/g3b.h>

#pragma thumb on

void G3C_Vtx10(W47_GXDLInfo *p, fx32 x, fx32 y, fx32 z) {
    G3CS_Direct1(p, 0x24, ((x >> 6) & 0x3ff) | (((y >> 6) & 0x3ff) << 10) | (((z >> 6) & 0x3ff) << 20));
    G3C_UpdateGXDLInfo(p, 1);
}

#pragma thumb reset
