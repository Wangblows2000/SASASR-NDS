#ifndef LIBS_NITROSDK_OS_OS_INIT_H
#define LIBS_NITROSDK_OS_OS_INIT_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void OSi_WaitVCount0(void);
void OS_Init(void);
void OSi_InitCommon(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_INIT_H */
