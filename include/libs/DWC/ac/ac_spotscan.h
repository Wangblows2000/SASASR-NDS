#ifndef LIBS_DWC_AC_AC_SPOTSCAN_H
#define LIBS_DWC_AC_AC_SPOTSCAN_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/ac/ac_main.h"

typedef struct SpotScan SpotScan;


#ifdef __cplusplus
extern "C" {
#endif

extern SpotScan sSpotScan_ac_spotscan;

s32 DWCi_SpotScan_Start(s32 p0);
s32 DWCi_SpotScan_Process(void);
void DWCi_SpotScan_Abort(void);
void DWCi_SpotScan_Free(void);
BOOL DWCi_SpotScan_IsPrintable(const u8 *s);
void DWCi_SpotScan_OnInitialized(void);
void DWCi_SpotScan_OnScanned(void);
void DWCi_SpotScan_OnScanEnded(void);
void DWCi_SpotScan_OnEnded(void);
void DWCi_SpotScan_OnFailed(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AC_AC_SPOTSCAN_H */
