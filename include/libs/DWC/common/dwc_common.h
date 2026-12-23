#ifndef LIBS_DWC_COMMON_DWC_COMMON_H
#define LIBS_DWC_COMMON_DWC_COMMON_H

#include <nitro/types.h>
#include "base.h"
#include "game/Items/Pickup.h"

typedef struct Random Random;


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210eb98[];
extern Random sRandom_dwc_common;

void DWC_SetCommonKeyValueString(s32 p0, s32 p1, s32 p2, s32 p3);
void DWC_AddCommonKeyValueString(s32 p0, s32 p1, s32 p2, s32 p3);
s32 DWC_GetCommonValueString(const char *key, char *out, const char *src, s32 ch);
u32 DWCi_GetMathRand32(u32 max);
s32 DWCi_WStrLen(const u16 *s);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_COMMON_DWC_COMMON_H */
