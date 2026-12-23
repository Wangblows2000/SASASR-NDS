#ifndef LIBS_DWC_UTIL_UTIL_VRAM_H
#define LIBS_DWC_UTIL_UTIL_VRAM_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u32 sSavedBanks_util_vram[];

void DWCUtilVram_Init(void);
void DWCUtilVram_Shutdown(void);
void DWCUtilVram_ClearAll(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_VRAM_H */
