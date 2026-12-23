#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u16 f4;
    u16 pad6;
    u32 f8;
    u16 fc;
    u16 pade;
    u32 f10;
    u8 f14;
    u8 f15;
    u16 pad16;
    void *f18;
    u32 f1c;
    u32 pad20;
    u32 f24;
    u32 pad28;
} UnkStruct_020b2ddc;

void *gsimalloc(u32 size);
void gsifree(void *p);
void *TableNew2(s32 a, s32 b, s32 c, void *hash, void *cmp, void *free);
void KeyValHashKey(void);
void KeyValCompareKey(void);
void KeyValFree(void);

UnkStruct_020b2ddc *SBAllocServer(void *unused, u32 a, u16 b) {
    UnkStruct_020b2ddc *p = gsimalloc(sizeof(UnkStruct_020b2ddc));
    if (p == 0) {
        return 0;
    }
    p->f18 = TableNew2(8, 8, 4, KeyValHashKey, KeyValCompareKey, KeyValFree);
    if (p->f18 == 0) {
        gsifree(p);
        return 0;
    }
    p->f14 = 0;
    p->f15 = 0;
    p->f24 = 0;
    p->f1c = 0;
    p->f10 = 0;
    p->f0 = a;
    p->f4 = b;
    p->f8 = 0;
    p->fc = 0;
    return p;
}

#pragma thumb reset
