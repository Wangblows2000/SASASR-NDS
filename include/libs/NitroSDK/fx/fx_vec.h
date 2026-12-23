#ifndef LIBS_NITROSDK_FX_FX_VEC_H
#define LIBS_NITROSDK_FX_FX_VEC_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct VecFx32 VecFx32;


#ifdef __cplusplus
extern "C" {
#endif

void VEC_Add(u8 *p0, u8 *p1, u8 *p2);
fx32 VEC_DotProduct(const VecFx32 *a, const VecFx32 *b);
void VEC_CrossProduct(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
fx32 VEC_Mag(const VecFx32 *v);
void VEC_Normalize(const VecFx32 *src, VecFx32 *dst);
fx32 VEC_Distance(const VecFx32 *a, const VecFx32 *b);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FX_FX_VEC_H */
