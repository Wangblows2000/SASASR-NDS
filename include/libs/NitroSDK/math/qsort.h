#ifndef LIBS_NITROSDK_MATH_QSORT_H
#define LIBS_NITROSDK_MATH_QSORT_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void MATH_QSort(void *base, u32 n, u32 size, int (*cmp)(const void *, const void *), void *stack);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MATH_QSORT_H */
