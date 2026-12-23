#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *list;
} UnkCtx_020b3798;

s32 ArrayLength(void *list);
void **ArrayNth(void *list, s32 i);
void SBServerListAddToDeadList(UnkCtx_020b3798 *c, void *p);
void ArrayClear(void *list);
void SBFreeDeadList(UnkCtx_020b3798 *c);

void SBServerListClear(UnkCtx_020b3798 *c) {
    s32 n = ArrayLength(c->list);
    s32 i;
    for (i = 0; i < n; i++) {
        SBServerListAddToDeadList(c, *ArrayNth(c->list, i));
    }
    ArrayClear(c->list);
    SBFreeDeadList(c);
}

#pragma thumb reset
