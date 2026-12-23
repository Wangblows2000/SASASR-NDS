#include <nitro/types.h>
#pragma thumb on
void *DWC_AllocEx(void *a, u32 size, u32 c);
u32 DWCi_GetMemSize(void *p);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void DWC_Free(void *a, void *p, u32 n);
void *DWC_ReallocEx(void *a, void *src, u32 len, u32 n, u32 c) {
    void *r = DWC_AllocEx(a, n, c);
    if (r == NULL) return NULL;
    if (src != NULL) {
        len = DWCi_GetMemSize(src);
        if (len <= n) n = len;
        MI_CpuCopy8(src, r, n);
        DWC_Free(a, src, len);
    }
    return r;
}
#pragma thumb reset
