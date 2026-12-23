#ifndef LIBS_DWC_BASE_DWC_PLATFORM_H
#define LIBS_DWC_BASE_DWC_PLATFORM_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210d3e8[];
extern char sGameCodeString_dwc_platform[8];

u64 DWCi_unk_020759a0(void);
s32 DWCi_GetPlatformName(void);
char *DWCi_GetGameCodeString(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_BASE_DWC_PLATFORM_H */
