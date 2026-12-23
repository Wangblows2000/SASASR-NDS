#ifndef LIBS_MSL_COMMON_MEM_H
#define LIBS_MSL_COMMON_MEM_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void *memcpy(void *dst, const void *src, u32 n);
void *memmove(void *dst, const void *src, u32 n);
s32 memset(s32 p0);
void *memchr(const void *src, int c, u32 n);
void *__memrchr(const void *src, int c, u32 n);
int memcmp(const void *a, const void *b, u32 n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_MEM_H */
