#ifndef LIBS_NITROWIFI_SOC_SOCL_MISC_H
#define LIBS_NITROWIFI_SOC_SOCL_MISC_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u32 CPSGatewayIp;
extern u32 CPSDnsIp[2];

s32 SOCLi_RoundUp4(s32 p0);
void SOCLi_InitSocketCount(void);
BOOL SOCLi_IsPeerAddress(u32 mask, u32 addr, u32 self);
BOOL SOCLi_IsHostAddress(u32 mask, u32 addr);
BOOL SOCLi_CheckAddressConfig(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SOC_SOCL_MISC_H */
