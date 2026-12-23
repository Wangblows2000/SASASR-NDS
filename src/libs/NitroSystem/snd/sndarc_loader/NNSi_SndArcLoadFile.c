#include <nitro/types.h>

#pragma thumb on

u32 NNS_SndArcGetFileSize(u32 idx);
void *NNS_SndHeapAlloc(void *h, u32 size, void (*cb)(void *, u32, u32, u32), u32 arg0, u32 arg1);
int NNS_SndArcReadFile(u32 idx, void *dst, int size, u32 ofs);
void DC_StoreRange(void *p, u32 size);

void *NNSi_SndArcLoadFile(u32 idx, void (*cb)(void *, u32, u32, u32), u32 arg0, u32 arg1, void *heap) {
    u32 size = NNS_SndArcGetFileSize(idx);
    void *p;
    if (size == 0) {
        return NULL;
    }
    if (heap == NULL) {
        return NULL;
    }
    p = NNS_SndHeapAlloc(heap, size + 0x20, cb, arg0, arg1);
    if (p == NULL) {
        return NULL;
    }
    if (NNS_SndArcReadFile(idx, p, size, 0) != size) {
        return NULL;
    }
    DC_StoreRange(p, size);
    return p;
}

#pragma thumb reset
