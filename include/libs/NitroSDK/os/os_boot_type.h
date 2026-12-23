#ifndef LIBS_NITROSDK_OS_OS_BOOT_TYPE_H
#define LIBS_NITROSDK_OS_OS_BOOT_TYPE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

s32 OS_GetBootType(void);
s32 OS_GetBootInfo(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_BOOT_TYPE_H */
