#ifndef LIBS_MSL_COMMON_QSORT_H
#define LIBS_MSL_COMMON_QSORT_H

#include <nitro/types.h>
#include "base.h"

typedef s32 (*UnkCmp_020e2a58)(const void *, const void *);

#ifdef __cplusplus
extern "C" {
#endif

void qsort(void *base, u32 n, u32 size, UnkCmp_020e2a58 cmp);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_QSORT_H */
