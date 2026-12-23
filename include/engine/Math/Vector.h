#ifndef ENGINE_MATH_VECTOR_H
#define ENGINE_MATH_VECTOR_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct VecFx32 VecFx32;


#ifdef __cplusplus
extern "C" {
#endif

extern s32 gVecOne[];

BOOL Segment_IntersectsSphere(const VecFx32 *p, fx32 r, const VecFx32 *s0, const VecFx32 *s1, fx32 r2);
fx32 Line_GetDistance(const VecFx32 *p, VecFx32 *s0, VecFx32 *s1);
fx32 Segment_GetParamXZ(const VecFx32 *a, const VecFx32 *b, const VecFx32 *c);
void __sinit_Vector_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_MATH_VECTOR_H */
