#include <nitro/types.h>
#include <w47/g3b.h>

#pragma thumb on

void G3C_TexCoord(W47_GXDLInfo *p, fx32 s, fx32 t) {
    G3CS_Direct1(p, 0x22, (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16));
    G3C_UpdateGXDLInfo(p, 1);
}

#pragma thumb reset
