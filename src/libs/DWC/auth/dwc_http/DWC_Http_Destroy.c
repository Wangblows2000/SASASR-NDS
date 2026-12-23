#include <nitro/types.h>

#pragma thumb on

typedef void (*FreeFn)(u32 a, void *p, u32 c);
void DWCi_Http_FreeResultEntries(u8 *o, void *p, u32 n);
void DWCi_Http_FreeBuffer(u8 *o, void *p);
void MI_CpuFill8(void *p, u32 v, u32 n);

void DWC_Http_Destroy(u8 *o) {
    FreeFn fn = *(FreeFn *)(o + 0x1014);
    if (o == NULL) {
        return;
    }
    DWCi_Http_FreeResultEntries(o, o + 0x1a74, 0x20);
    DWCi_Http_FreeBuffer(o, o + 0x1a44);
    DWCi_Http_FreeBuffer(o, o + 0x1a34);
    if (*(void **)(o + 0x1a08) != NULL) {
        fn(0, *(void **)(o + 0x1a08), 0);
        *(void **)(o + 0x1a08) = NULL;
    }
    if (*(void **)(o + 0x1a0c) != NULL) {
        fn(0, *(void **)(o + 0x1a0c), 0);
        *(void **)(o + 0x1a0c) = NULL;
    }
    MI_CpuFill8(o, 0, 0x1c50);
}

#pragma thumb reset
