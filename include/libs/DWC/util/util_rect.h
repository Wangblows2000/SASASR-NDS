#ifndef LIBS_DWC_UTIL_UTIL_RECT_H
#define LIBS_DWC_UTIL_UTIL_RECT_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void DWCUtilRect_SetPoint(s32 p0, s32 p1, u8 *p2);
void DWCUtilRect_Set(u16 a, u16 b, u16 c, u16 d, u16 *out);
void DWCUtilRect_SetPosSize(u8 *p0, u8 *p1, u8 *p2);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_RECT_H */
