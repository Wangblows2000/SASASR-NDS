#ifndef LIBS_NITROSYSTEM_G2D_G2DI_MTX32_H
#define LIBS_NITROSYSTEM_G2D_G2DI_MTX32_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct UnkMtx_020c2cf0 UnkMtx_020c2cf0;

struct UnkMtx_020c2cf0 {
    fx32 m[6];
};

#ifdef __cplusplus
extern "C" {
#endif

void NNSi_G2dMtxConcat32(const UnkMtx_020c2cf0 *a, const UnkMtx_020c2cf0 *b, UnkMtx_020c2cf0 *ab);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2DI_MTX32_H */
