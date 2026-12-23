#ifndef LIBS_NITROSDK_OS_OS_TICK_H
#define LIBS_NITROSDK_OS_OS_TICK_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_alloc.h"

typedef struct OSiTickStatics OSiTickStatics;


#ifdef __cplusplus
extern "C" {
#endif

extern OSiTickStatics OSi_UseTick;

void OS_InitTick(void);
s32 OS_IsTickAvailable(void);
void OSi_CountUpTick(void);
u64 OS_GetTick(void);
void OS_GetTickLo(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_TICK_H */
