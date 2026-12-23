#ifndef LIBS_DWC_AC_AC_NETWORK_H
#define LIBS_DWC_AC_AC_NETWORK_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 kDefaultSocConfig_ac_network[];
extern u8 SOCLiYieldWait[];
extern s32 CPSNoIpReason;

u32 DWCi_AC_ProcessNetwork(void);
s32 DWCi_AC_StartSoc(s32 p0);
u32 DWCi_AC_WaitForIpAddress(u8 *o);
s32 DWCi_AC_StartNetcheck(void);
s32 DWCi_AC_WaitForNetcheck(s32 p0);
s32 DWCi_AC_SaveConnectedAp(s32 p0);
u32 DWCi_AC_StopSoc(void);
void DWCi_AC_MakeSocConfig(const u32 *id, u8 *o, u32 *cfg);
u32 DWCi_AC_ReadIpAddr(const u8 *p);
u32 DWCi_AC_PrefixToNetmask(u8 n);
void DWCi_AC_SetDnsServers(u8 *o);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AC_AC_NETWORK_H */
