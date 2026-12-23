#ifndef LIBS_NITROSDK_GX_GX_BGCNT_H
#define LIBS_NITROSDK_GX_GX_BGCNT_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

s32 G2_GetBG0ScrPtr(void);
s32 G2S_GetBG0ScrPtr(void);
s32 G2_GetBG1ScrPtr(void);
s32 G2S_GetBG1ScrPtr(void);
void *G2_GetBG2ScrPtr(void);
void *G2_GetBG3ScrPtr(void);
s32 G2_GetBG0CharPtr(void);
s32 G2S_GetBG0CharPtr(void);
s32 G2_GetBG1CharPtr(void);
s32 G2S_GetBG1CharPtr(void);
void *G2_GetBG2CharPtr(void);
void *G2_GetBG3CharPtr(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_GX_GX_BGCNT_H */
