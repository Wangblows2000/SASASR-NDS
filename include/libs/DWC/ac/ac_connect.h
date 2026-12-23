#ifndef LIBS_DWC_AC_AC_CONNECT_H
#define LIBS_DWC_AC_AC_CONNECT_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

s32 DWCi_AC_ProcessConnect(void);
s32 DWCi_AC_PrepareConnect(u8 *c);
s32 DWCi_AC_TryConnect(u8 *c);
u8 DWCi_AC_SelectApType(u8 *o);
s32 DWCi_AC_GetPowerModeOption(s32 p0);
s32 DWCi_AC_GetAuthModeOption(s32 p0);
BOOL DWCi_AC_MakeWepKey(u8 *o, s32 kind, u8 *out);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AC_AC_CONNECT_H */
