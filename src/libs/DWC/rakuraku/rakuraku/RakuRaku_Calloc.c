// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *x0;
    void *(*alloc)(u32 size);
} UnkStruct_0211ecf0;

extern UnkStruct_0211ecf0 sRakuRaku;
void memset(void *dst, int v, u32 n);

void *RakuRaku_Calloc(u32 n, u32 size) {
    u32 total = n * size;
    void *p = sRakuRaku.alloc(total);
    if (p != NULL) {
        memset(p, 0, total);
    }
    return p;
}

#pragma thumb reset
