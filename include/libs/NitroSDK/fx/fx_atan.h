#ifndef LIBS_NITROSDK_FX_FX_ATAN_H
#define LIBS_NITROSDK_FX_FX_ATAN_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"


#ifdef __cplusplus
extern "C" {
#endif

extern s16 FX_AtanTable_[];

s16 FX_Atan2(fx32 y, fx32 x);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FX_FX_ATAN_H */
