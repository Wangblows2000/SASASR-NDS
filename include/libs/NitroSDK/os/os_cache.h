#ifndef LIBS_NITROSDK_OS_OS_CACHE_H
#define LIBS_NITROSDK_OS_OS_CACHE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void DC_StoreAll(void);
void DC_FlushAll(void);
void DC_InvalidateRange(void *addr, u32 size);
void DC_StoreRange(void *addr, u32 size);
void DC_FlushRange(void *addr, u32 size);
void DC_WaitWriteBufferEmpty(void);
void IC_InvalidateAll(void);
void IC_InvalidateRange(void *addr, u32 size);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_CACHE_H */
