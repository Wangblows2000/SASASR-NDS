#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *list;
} UnkCtx_020b3798;

s32 func_0209ae5c(void *list);
void **func_0209ae60(void *list, s32 i);
void func_020b36f0(UnkCtx_020b3798 *c, void *p);
void func_0209b044(void *list);
void func_020b3760(UnkCtx_020b3798 *c);

void func_020b3798(UnkCtx_020b3798 *c) {
    s32 n = func_0209ae5c(c->list);
    s32 i;
    for (i = 0; i < n; i++) {
        func_020b36f0(c, *func_0209ae60(c->list, i));
    }
    func_0209b044(c->list);
    func_020b3760(c);
}

#pragma thumb reset
