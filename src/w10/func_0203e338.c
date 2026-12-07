#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkKey_0203e338;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    UnkKey_0203e338 f14;
} UnkStruct_0203e338;

void func_020c11e4(void *, s32 *);

UnkStruct_0203e338 *func_0203e338(UnkStruct_0203e338 *p, void *b, UnkKey_0203e338 k) {
    p->f0 = 0;
    p->f4 = 0;
    p->f8 = 0;
    p->fc = 0;
    p->f10 = 0;
    p->f14 = k;
    func_020c11e4(b, &p->f10);
    return p;
}

#pragma thumb reset
