// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *x0;
    void *(*alloc)(u32 size);
} UnkStruct_0211ecf0;

extern UnkStruct_0211ecf0 data_0211ecf0;
void func_020e12e0(void *dst, int v, u32 n);

void *func_0207bf34(u32 n, u32 size) {
    u32 total = n * size;
    void *p = data_0211ecf0.alloc(total);
    if (p != NULL) {
        func_020e12e0(p, 0, total);
    }
    return p;
}

#pragma thumb reset
