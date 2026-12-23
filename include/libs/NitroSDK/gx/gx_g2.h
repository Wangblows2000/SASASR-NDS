#ifndef LIBS_NITROSDK_GX_GX_G2_H
#define LIBS_NITROSDK_GX_GX_G2_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct UnkMtx22_020ce454 UnkMtx22_020ce454;
typedef struct UnkStruct_020ce52c UnkStruct_020ce52c;

struct UnkMtx22_020ce454 {
    fx32 m00, m01, m10, m11;
};

struct UnkStruct_020ce52c {
    u16 a;
    u16 b;
    u16 c;
};

#ifdef __cplusplus
extern "C" {
#endif

void G2x_SetBGyAffine_(u32 addr, const UnkMtx22_020ce454 *m, int cx, int cy, int x, int y);
void G2x_SetBlendAlpha_(u32 *p, u32 a, u32 b, u32 c, u32 d);
void G2x_SetBlendBrightness_(u8 *p0, s32 p1, s32 p2);
void G2x_SetBlendBrightnessExt_(UnkStruct_020ce52c *p, s32 x, s32 y, s32 z, s32 w, s32 v);
void G2x_ChangeBlendBrightness_(u8 *p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_GX_GX_G2_H */
