#include <nitro/types.h>

#pragma thumb on

void *func_02038338(u32 size);

typedef struct {
    u32 f0[6];
    u32 f18;
    s32 count;
    s32 cap;
    void **items;
} UnkStruct_0200c834;

UnkStruct_0200c834 *func_0200c834(UnkStruct_0200c834 *p) {
    p->count = 0;
    p->cap = 24;
    p->items = func_02038338(p->cap * sizeof(void *));
    p->f18 = 0;
    p->f0[0] = 0;
    p->f0[1] = 0;
    p->f0[2] = 0;
    p->f0[3] = 0;
    p->f0[4] = 0;
    p->f0[5] = 0;
    return p;
}

#pragma thumb reset
