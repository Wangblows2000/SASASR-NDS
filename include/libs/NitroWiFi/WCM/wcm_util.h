#ifndef LIBS_NITROWIFI_WCM_WCM_UTIL_H
#define LIBS_NITROWIFI_WCM_WCM_UTIL_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 wcmRssiIndex;
extern u8 wcmRssi[];

BOOL WCMi_IsSameMemory(const u8 *a, const u8 *b, u32 n);
void WCM_CompareBssID(s32 p0, s32 p1);
s32 WCM_GetLinkLevel(void);
s32 WcmGetLinkLevel(s32 p0);
u8 WCMi_GetRssiAverage(void);
void WCMi_ShelterRssi(s32 x);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_WCM_WCM_UTIL_H */
