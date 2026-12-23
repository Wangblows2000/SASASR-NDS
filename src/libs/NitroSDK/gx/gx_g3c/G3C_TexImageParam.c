#include <nitro/types.h>
#include <w47/g3b.h>

#pragma thumb on

void G3C_TexImageParam(W47_GXDLInfo *p, u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 pltt, u32 addr) {
    G3CS_Direct1(p, 0x2a, (addr >> 3) | (fmt << 26) | (gen << 30) | (s << 20) | (t << 23) | (rep << 16) | (flip << 18) | (pltt << 29));
    G3C_UpdateGXDLInfo(p, 1);
}

#pragma thumb reset
