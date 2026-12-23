#include <nitro/types.h>
#include <w47/g3b.h>

#pragma thumb on

void G3C_VtxXZ(W47_GXDLInfo *p, s32 a, s32 b) {
    G3CS_Direct1(p, 0x26, (u32)(u16)a | ((u32)(u16)b << 16));
    G3C_UpdateGXDLInfo(p, 1);
}

#pragma thumb reset
