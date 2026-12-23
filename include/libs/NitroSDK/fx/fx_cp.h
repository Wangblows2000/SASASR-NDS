#ifndef LIBS_NITROSDK_FX_FX_CP_H
#define LIBS_NITROSDK_FX_FX_CP_H

#include <nitro/types.h>
#include "base.h"

typedef s32 fx32;

#ifdef __cplusplus
extern "C" {
#endif

fx32 FX_Div(fx32 numer, fx32 denom);
fx32 FX_Inv(fx32 x);
s64 FX_InvFx64c(fx32 x);
fx32 FX_Sqrt(fx32 x);
fx32 FX_InvSqrt(fx32 x);
u64 FX_GetDivResultFx64c(void);
fx32 FX_GetDivResult(void);
void FX_InvAsync(fx32 x);
void FX_SqrtAsync(fx32 x);
fx32 FX_GetSqrtResult(void);
void FX_DivAsync(fx32 numer, fx32 denom);
s32 FX_DivS32(s32 numer, s32 denom);
s32 FX_ModS32(s32 numer, s32 denom);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FX_FX_CP_H */
