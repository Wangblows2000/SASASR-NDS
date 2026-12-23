#ifndef LIBS_NITROSDK_OS_OS_PROTECTIONREGION_H
#define LIBS_NITROSDK_OS_OS_PROTECTIONREGION_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 kProtectionRegionFuncs_os_protectionRegion[];

void OS_EnableICacheForProtectionRegion(u32 mask);
void OS_DisableICacheForProtectionRegion(u32 mask);
void OS_EnableDCacheForProtectionRegion(u32 mask);
void OS_DisableDCacheForProtectionRegion(u32 mask);
void OS_SetDPermissionsForProtectionRegion(u32 mask, u32 val);
void OS_EnableWriteBufferForProtectionRegion(u32 mask);
void OS_DisableWriteBufferForProtectionRegion(u32 mask);
void OS_SetProtectionRegionParam(s32 p0, s32 p1);
void OS_SetProtectionRegion0(u32 v);
void OS_SetProtectionRegion1(u32 v);
void OS_SetProtectionRegion2(u32 v);
void OS_SetProtectionRegion3(u32 region);
void OS_SetProtectionRegion4(u32 region);
void OS_SetProtectionRegion5(u32 region);
void OS_SetProtectionRegion6(u32 region);
void OS_SetProtectionRegion7(u32 region);
u32 OS_GetProtectionRegion0(void);
u32 OS_GetProtectionRegion1(void);
u32 OS_GetProtectionRegion2(void);
u32 OS_GetProtectionRegion3(void);
u32 OS_GetProtectionRegion4(void);
u32 OS_GetProtectionRegion5(void);
u32 OS_GetProtectionRegion6(void);
u32 OS_GetProtectionRegion7(void);
void OS_SetProtectionRegion(s32 p0, s32 p1, s32 p2);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_PROTECTIONREGION_H */
