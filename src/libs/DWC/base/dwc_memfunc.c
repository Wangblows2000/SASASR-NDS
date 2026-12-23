#include <nitro/types.h>
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkStruct_0211dd50 UnkStruct_0211dd50;

struct UnkStruct_0211dd50 {
    u32 f0;
    void *(*f4)(void *a, void *b, u32 c);
};

#pragma thumb on

s32 DWCi_GetMemHeader(s32 p0) {
    return (s32)((u8 *)p0 + -0x20);
}

u8 *DWCi_InitMemHeader(u8 *o, u32 v) {
    *(u32 *)(o + 0) = 0x4457434d;
    *(u32 *)(o + 4) = v;
    return o + 0x20;
}

s32 DWCi_GetMemSize(void) {
    s32 t0 = ((s32 (*)())DWCi_GetMemHeader)();
    return *(u32 *)((u8 *)t0 + 0x4);
}

void DWC_SetMemFunc(s32 p0, s32 p1) {
    *(u32 *)((u8 *)sMemFunc_dwc_memfunc + 0x4) = p0;
    *(u32 *)sMemFunc_dwc_memfunc = p1;
}

void DWC_Alloc(s32 p0, s32 p1) {
    DWC_AllocEx((void *)p0, (u8 *)p1, 0x20);
}

void *DWC_AllocEx(void *a, u8 *b, u32 c) {
    void *r = (*(UnkStruct_0211dd50 *)sMemFunc_dwc_memfunc).f4(a, b + 0x20, c);
    if (r == NULL) {
        return NULL;
    }
    return DWCi_InitMemHeader(r, (u32)b);
}

void DWC_Free(s32 p0, s32 p1) {
    if ((s32)p1 != 0) {
        s32 t0 = DWCi_GetMemHeader(p1);
        ((s32 (*)())*(u32 *)sMemFunc_dwc_memfunc)(p0, t0, (*(u32 *)((u8 *)t0 + 0x4) + 0x20));
    }
}

void DWC_Realloc(s32 p0, s32 p1, s32 p2, s32 p3) {
    DWC_ReallocEx((void *)p0, (void *)p1, p2, p3, 0x20);
}

void *DWC_ReallocEx(void *a, void *src, u32 len, u32 n, u32 c) {
    void *r = DWC_AllocEx(a, (u8 *)n, c);
    if (r == NULL) return NULL;
    if (src != NULL) {
        len = ((u32 (*)(void *))DWCi_GetMemSize)(src);
        if (len <= n) n = len;
        MI_CpuCopy8(src, r, n);
        ((void (*)(void *, void *, u32))DWC_Free)(a, src, len);
    }
    return r;
}

void DWCi_GsMalloc(s32 p0) {
    DWC_Alloc(9, p0);
}

void DWCi_GsRealloc(s32 p0, s32 p1) {
    DWC_Realloc(9, p0, p1, p1);
}

void DWCi_GsFree(s32 p0) {
    ((s32 (*)())DWC_Free)(9, p0, 0);
}

void DWCi_GsMemalign(s32 p0, s32 p1) {
    DWC_AllocEx((void *)9, (u8 *)p1, p0);
}

#pragma thumb reset

