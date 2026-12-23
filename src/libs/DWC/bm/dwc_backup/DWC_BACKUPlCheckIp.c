#include <nitro/types.h>

#pragma thumb on

BOOL DWC_BACKUPlCheckAddress(const void *a, const void *b);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

BOOL DWC_BACKUPlCheckIp(const void *a, const void *b) {
    u32 va;
    u32 vb;
    if (!DWC_BACKUPlCheckAddress(a, b)) {
        return FALSE;
    }
    MI_CpuCopy8(a, &va, 4);
    MI_CpuCopy8(b, &vb, 4);
    if (va & ~vb) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
