#ifndef LIBS_NITROSDK_FX_FX_H
#define LIBS_NITROSDK_FX_FX_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Fx Fx;

struct Fx {
    /* 000 */ fx32 value;
};

#ifdef __cplusplus
extern "C" {
#endif

void FX_Init(void);
fx32 FX_Mul(fx32 a, fx32 b);
fx32 FX_Mul32x64c(fx32 a, s64 b);
u16 FX_AcosIdx(fx32 x);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FX_FX_H */
