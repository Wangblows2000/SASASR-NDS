#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *(*f4)(void *a, void *b, u32 c);
} UnkStruct_0211dd50;

extern UnkStruct_0211dd50 sMemFunc_dwc_memfunc;

void *DWCi_InitMemHeader(void *p, void *q);

void *DWC_AllocEx(void *a, u8 *b, u32 c) {
    void *r = sMemFunc_dwc_memfunc.f4(a, b + 0x20, c);
    if (r == NULL) {
        return NULL;
    }
    return DWCi_InitMemHeader(r, b);
}

#pragma thumb reset
