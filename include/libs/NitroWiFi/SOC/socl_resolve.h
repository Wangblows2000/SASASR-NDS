#ifndef LIBS_NITROWIFI_SOC_SOCL_RESOLVE_H
#define LIBS_NITROWIFI_SOC_SOCL_RESOLVE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u32 SOCLiDhcpState;
extern u32 CPSMode;

s32 SOCL_Resolve(void *arg);
s32 SOCL_InetAtoH(s32 p0);
s32 SOCL_SetResolver(u32 a, u32 b);
void *SOCL_GetHostID(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SOC_SOCL_RESOLVE_H */
