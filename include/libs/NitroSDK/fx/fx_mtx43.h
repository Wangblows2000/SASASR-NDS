#ifndef LIBS_NITROSDK_FX_FX_MTX43_H
#define LIBS_NITROSDK_FX_FX_MTX43_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Mtx43 Mtx43;
typedef struct VecFx32 VecFx32;

struct Mtx43 { fx32 m[12]; };

#ifdef __cplusplus
extern "C" {
#endif

void MTX_Identity43_(void *m);
void MTX_Copy43To44_(const void *src, void *dst);
void MTX_Concat43(const Mtx43 *a, const Mtx43 *b, Mtx43 *ab);
void MTX_MultVec43(const VecFx32 *v, const fx32 *m, VecFx32 *out);
void MTX_LookAt(const VecFx32 *cam, const VecFx32 *up, const VecFx32 *at, fx32 *m);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FX_FX_MTX43_H */
