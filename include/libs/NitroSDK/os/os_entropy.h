#ifndef LIBS_NITROSDK_OS_OS_ENTROPY_H
#define LIBS_NITROSDK_OS_OS_ENTROPY_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern volatile u64 OSi_TickCounter;

void OS_GetLowEntropyData(u32 *seed);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_ENTROPY_H */
