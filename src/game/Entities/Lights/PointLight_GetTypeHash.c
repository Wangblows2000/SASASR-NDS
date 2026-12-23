/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sPointLightTypeHashGuard[];
extern u8 sPointLightTypeHash[];
extern u8 data_02104490[];
s32 NameHash_FromString();

s32 PointLight_GetTypeHash(u8 *p0, s32 p1) {
    u32 t0 = *(u32 *)sPointLightTypeHashGuard;
    if ((t0 & 1) == 0) {
        s32 t1 = NameHash_FromString(sPointLightTypeHash, data_02104490);
        *(u32 *)sPointLightTypeHash = t1;
        u32 t2 = *(u32 *)sPointLightTypeHashGuard;
        *(u32 *)sPointLightTypeHashGuard = (t2 | 1);
    }
    u32 t3 = *(u32 *)sPointLightTypeHash;
    *(u32 *)p0 = t3;
    return t3;
}

#pragma thumb reset
