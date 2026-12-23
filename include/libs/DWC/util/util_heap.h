#ifndef LIBS_DWC_UTIL_UTIL_HEAP_H
#define LIBS_DWC_UTIL_UTIL_HEAP_H

#include <nitro/types.h>
#include "base.h"

typedef struct Heap Heap;


#ifdef __cplusplus
extern "C" {
#endif

extern Heap *sHeap_util_heap;

void DWCUtilHeap_Init(s32 p0);
void DWCUtilHeap_Shutdown(void);
s32 DWCUtilHeap_AllocRaw(s32 p0, s32 p1);
s32 DWCUtilHeap_Alloc(s32 p0);
void DWCUtilHeap_FreeAndClear(u8 *p0);
void DWCUtilHeap_Free(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_HEAP_H */
