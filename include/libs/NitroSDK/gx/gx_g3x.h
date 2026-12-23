#ifndef LIBS_NITROSDK_GX_GX_G3X_H
#define LIBS_NITROSDK_GX_GX_G3X_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void G3X_Init(void);
void G3X_Reset(void);
void G3X_ClearFifo(void);
void G3X_InitMtxStack(void);
void G3X_ResetMtxStack(void);
void G3X_SetFog(s32 p0, s32 p1, s32 p2, s32 p3);
void G3X_SetFogTable(s32 p0);
void G3X_SetToonTable(s32 p0);
void G3X_SetClearColor(u32 color, u32 alpha, u16 depth, u32 id, BOOL fog);
void G3X_InitTable(void);
s32 G3X_GetMtxStackLevelPV(u8 *p0);
s32 G3X_GetMtxStackLevelPJ(u8 *p0);
void G3X_SetDisp1DotDepth(s32 p0);
void GXi_NopClearFifo128_(volatile void *p);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_GX_GX_G3X_H */
