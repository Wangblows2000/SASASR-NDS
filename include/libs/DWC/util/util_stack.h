#ifndef LIBS_DWC_UTIL_UTIL_STACK_H
#define LIBS_DWC_UTIL_UTIL_STACK_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilStack DWCUtilStack;

struct DWCUtilStack {
    /* 000 */ u16 size;  /* capacity + 1; one slot always stays free */
    /* 002 */ u8 bottom;  /* always 0; equal to top = empty */
    /* 003 */ u8 top;  /* index of the next free slot; therefore capacity is at most 255 */
    /* 004 */ void *items[1];  /* variable length */
};

#ifdef __cplusplus
extern "C" {
#endif

void DWCUtilStack_Create(s32 p0);
DWCUtilStack *DWCUtilStack_CreateFilled(s32 n, u32 start, u32 step);
void DWCUtilStack_Destroy(void *p);
void DWCUtilStack_Push(u8 *p0, s32 p1);
u32 DWCUtilStack_Pop(DWCUtilStack *q);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_STACK_H */
