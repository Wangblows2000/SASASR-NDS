#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *list;
} UnkCtx_020b36a0;

s32 func_0209ae5c(void *list);
void **func_0209ae60(void *list, s32 i);
u32 func_020b298c(void *p);
u16 func_020b29a8(void *p);

s32 func_020b36a0(UnkCtx_020b36a0 *c, u32 addr, u16 port) {
    s32 n;
    void *p;
    s32 i;
    n = func_0209ae5c(c->list);
    for (i = 0; i < n; i++) {
        p = *func_0209ae60(c->list, i);
        if (addr == func_020b298c(p) && port == func_020b29a8(p)) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset
