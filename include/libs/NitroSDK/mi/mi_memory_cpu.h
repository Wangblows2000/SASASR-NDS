#ifndef LIBS_NITROSDK_MI_MI_MEMORY_CPU_H
#define LIBS_NITROSDK_MI_MI_MEMORY_CPU_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

s32 MI_CpuCompare(const void *a, const void *b, u32 size);
void MI_CpuCopy(const void *src, void *dst, u32 size);
void MI_CpuMove(const void *src, void *dst, u32 size);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MI_MI_MEMORY_CPU_H */
