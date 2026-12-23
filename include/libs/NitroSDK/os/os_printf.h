#ifndef LIBS_NITROSDK_OS_OS_PRINTF_H
#define LIBS_NITROSDK_OS_OS_PRINTF_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

int OS_SPrintf(void *dst, const char *fmt, ...);
void OS_VSPrintf(s32 p0, s32 p1, s32 p2);
int OS_SNPrintf(void *dst, u32 n, const char *fmt, ...);
void OS_VSNPrintf(s32 p0, s32 p1, s32 p2, s32 p3);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_PRINTF_H */
