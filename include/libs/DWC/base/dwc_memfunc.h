#ifndef LIBS_DWC_BASE_DWC_MEMFUNC_H
#define LIBS_DWC_BASE_DWC_MEMFUNC_H

#include <nitro/types.h>
#include "base.h"

#define DWC_MEM_MAGIC        0x4457434d   /* 'DWCM' */
#define DWC_MEM_HEADER_SIZE  0x20

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sMemFunc_dwc_memfunc[];

s32 DWCi_GetMemHeader(s32 p0);
u8 *DWCi_InitMemHeader(u8 *o, u32 v);
s32 DWCi_GetMemSize(void);
void DWC_SetMemFunc(s32 p0, s32 p1);
void DWC_Alloc(s32 p0, s32 p1);
void *DWC_AllocEx(void *a, u8 *b, u32 c);
void DWC_Free(s32 p0, s32 p1);
void DWC_Realloc(s32 p0, s32 p1, s32 p2, s32 p3);
void *DWC_ReallocEx(void *a, void *src, u32 len, u32 n, u32 c);
void DWCi_GsMalloc(s32 p0);
void DWCi_GsRealloc(s32 p0, s32 p1);
void DWCi_GsFree(s32 p0);
void DWCi_GsMemalign(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_BASE_DWC_MEMFUNC_H */
