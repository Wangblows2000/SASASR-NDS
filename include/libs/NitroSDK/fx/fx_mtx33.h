#ifndef LIBS_NITROSDK_FX_FX_MTX33_H
#define LIBS_NITROSDK_FX_FX_MTX33_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Mtx33_020cc738 Mtx33_020cc738;
typedef struct Mtx33_020cc88c Mtx33_020cc88c;
typedef struct Mtx33_020ccb70 Mtx33_020ccb70;
typedef struct VecFx32 VecFx32;

struct Mtx33_020ccb70 {
    fx32 _00, _01, _02;
    fx32 _10, _11, _12;
    fx32 _20, _21, _22;
};

struct Mtx33_020cc88c {
    fx32 m[9];
};

struct Mtx33_020cc738 {
    fx32 m[9];
};

#ifdef __cplusplus
extern "C" {
#endif

void MTX_Identity33_(void *m);
void MTX_Transpose33_(const fx32 *src, fx32 *dst);
void MTX_RotX33_(u8 *p0, s32 p1, s32 p2);
void MTX_RotY33_(fx32 *m, fx32 s, fx32 c);
void MTX_RotZ33_(fx32 *m, fx32 s, fx32 c);
void MTX_RotAxis33(Mtx33_020cc738 *mtx, const VecFx32 *vec, fx32 sinVal, fx32 cosVal);
s32 MTX_Inverse33(const Mtx33_020cc88c *src, Mtx33_020cc88c *dst);
void MTX_Concat33(const Mtx33_020ccb70 *a, const Mtx33_020ccb70 *b, Mtx33_020ccb70 *dst);
void MTX_MultVec33(const VecFx32 *v, const fx32 *m, VecFx32 *out);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FX_FX_MTX33_H */
