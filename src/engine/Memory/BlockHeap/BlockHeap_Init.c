#include <nitro/types.h>

#pragma thumb on

typedef struct UnkBlk_0205e5a4 {
    struct UnkBlk_0205e5a4 *f0;
    struct UnkBlk_0205e5a4 *f4;
    struct UnkBlk_0205e5a4 *f8;
    struct UnkBlk_0205e5a4 *fc;
} UnkBlk_0205e5a4;

typedef struct {
    u8 pad0[0x10];
    UnkBlk_0205e5a4 *f10;
    u32 f14;
    u32 f18;
} UnkStruct_0205e5a4;

void BlockHeap_Init(UnkStruct_0205e5a4 *p, u32 start, u32 size) {
    UnkBlk_0205e5a4 *a;
    UnkBlk_0205e5a4 *b;
    p->f14 = start;
    a = (UnkBlk_0205e5a4 *)((start + 7) & ~7);
    p->f10 = (UnkBlk_0205e5a4 *)((start + size - 0x10) & ~7);
    p->f10->f0 = a;
    p->f10->f4 = a;
    p->f10->f8 = a;
    p->f10->fc = a;
    b = p->f10;
    a->f0 = b;
    a->f4 = p->f10;
    a->f8 = p->f10;
    a->fc = p->f10;
    p->f18 = (u32)b - (u32)a;
}

#pragma thumb reset
