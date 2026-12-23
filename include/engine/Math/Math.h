#ifndef ENGINE_MATH_MATH_H
#define ENGINE_MATH_MATH_H

#include <nitro/types.h>
#include "base.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Mtx33_01ffeb98 Mtx33_01ffeb98;
typedef struct Mtx_01ffe95c Mtx_01ffe95c;
typedef struct Pt_02037420 Pt_02037420;
typedef struct VecFx32 VecFx32;

struct Mtx_01ffe95c { VecFx32 r[3]; };

struct Mtx33_01ffeb98 { s32 m[3][3]; };

struct Pt_02037420 { s32 x, y; };

#ifdef __cplusplus
extern "C" {
#endif

void Mtx33_Lerp(const Mtx_01ffe95c *a, const Mtx_01ffe95c *b, fx32 t, Mtx_01ffe95c *out);
void Mtx33_Mul(const Mtx33_01ffeb98 *a, const Mtx33_01ffeb98 *b, Mtx33_01ffeb98 *ab);
void Plane_Normalize(fx32 *q);
fx32 Plane_GetDistance(fx32 *a, fx32 *b);
BOOL QuadBounds_ContainsPoint(s32 x, s32 y, Pt_02037420 *q);
void Frustum_FromClipMatrix(fx32 *out, const fx32 *m, u8 normalize);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_MATH_MATH_H */
