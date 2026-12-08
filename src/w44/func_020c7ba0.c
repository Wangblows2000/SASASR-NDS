#include <nitro/types.h>

#pragma thumb on

u32 func_020c772c(u32 idx);
void *func_020c794c(void *h, u32 size, void (*cb)(void *, u32, u32, u32), u32 arg0, u32 arg1);
int func_020c774c(u32 idx, void *dst, int size, u32 ofs);
void func_020d7510(void *p, u32 size);

void *func_020c7ba0(u32 idx, void (*cb)(void *, u32, u32, u32), u32 arg0, u32 arg1, void *heap) {
    u32 size = func_020c772c(idx);
    void *p;
    if (size == 0) {
        return NULL;
    }
    if (heap == NULL) {
        return NULL;
    }
    p = func_020c794c(heap, size + 0x20, cb, arg0, arg1);
    if (p == NULL) {
        return NULL;
    }
    if (func_020c774c(idx, p, size, 0) != size) {
        return NULL;
    }
    func_020d7510(p, size);
    return p;
}

#pragma thumb reset
