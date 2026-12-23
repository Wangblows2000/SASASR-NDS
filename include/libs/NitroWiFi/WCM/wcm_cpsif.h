#ifndef LIBS_NITROWIFI_WCM_WCM_CPSIF_H
#define LIBS_NITROWIFI_WCM_WCM_CPSIF_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 wcmCpsifw[];
extern u8 data_02121b90[];
extern u8 data_02121bb4[];

void WCMi_InitCpsif(void);
void WCMi_CpsifRecvCallback(u32 a, u32 b, u32 c, u32 d);
s32 WCMi_GetCpsifWork(void);
void *WCM_GetApMacAddress(void);
void *WCM_GetApEssid(u16 *out);
void WCM_SetRecvDCFCallback(s32 p0);
int WCM_SendDCFData(void *a, const void *src1, int n1, const void *src2, int n2);
void WcmCpsifUnlockMutexInIRQ(u8 *p0);
void WCMi_SetCpsifMacAddress(s32 p0);
u32 WcmCpsifJoinFrame(void *ctx, u8 *dst, const void *src, u32 n, const void *src2, u32 n2);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_WCM_WCM_CPSIF_H */
