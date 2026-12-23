#ifndef LIBS_DWC_AC_AC_CLEANUP_H
#define LIBS_DWC_AC_AC_CLEANUP_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

BOOL DWCi_AC_CleanupStep(u8 *state);
s32 DWCi_AC_CleanupWcm(void);
BOOL DWCi_AC_CleanupSoc(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AC_AC_CLEANUP_H */
