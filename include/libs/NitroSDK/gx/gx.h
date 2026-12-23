#ifndef LIBS_NITROSDK_GX_GX_H
#define LIBS_NITROSDK_GX_GX_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 sIsDispOn[];
extern u8 sDispMode[];

void GX_Init(void);
void GX_SetVCountEqVal(s32 v);
u32 GX_VBlankIntr(BOOL on);
s32 GX_IsDispOn(void);
void GX_DispOff(void);
s32 GX_DispOn(void);
void GX_SetGraphicsMode(u32 mode, u32 bg, u32 dim);
void GXS_SetGraphicsMode(s32 p0);
void GXx_SetMasterBrightness_(u16 *dst, s32 v);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_GX_GX_H */
