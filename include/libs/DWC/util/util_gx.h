#ifndef LIBS_DWC_UTIL_UTIL_GX_H
#define LIBS_DWC_UTIL_UTIL_GX_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void DWCUtilGx_ShowPlanes(s32 screen, u32 planes);
void DWCUtilGx_HidePlanes(s32 screen, u32 planes);
void DWCUtilGx_SetWindowRect(s32 screen, s32 win, u16 *r);
void DWCUtilGx_SetWindowPlanes(s32 screen, s32 which, u32 plane, BOOL eff);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_GX_H */
