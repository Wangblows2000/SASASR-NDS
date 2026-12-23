#ifndef LIBS_NITROSDK_FX_FX_SINCOS_H
#define LIBS_NITROSDK_FX_FX_SINCOS_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"


#ifdef __cplusplus
extern "C" {
#endif

u64 FXi_SinOctant(u64 x);
u64 FXi_CosOctant(u64 x);
s64 FX_SinFx64c(fx32 x);
s64 FX_CosFx64c(fx32 x);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FX_FX_SINCOS_H */
