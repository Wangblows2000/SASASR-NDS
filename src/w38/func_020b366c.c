#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *list;
} UnkCtx_020b366c;

s32 func_0209ae5c(void *list);
u32 *func_0209ae60(void *list, s32 i);

s32 func_020b366c(UnkCtx_020b366c *c, u32 v) {
    s32 n = func_0209ae5c(c->list);
    s32 i;
    for (i = 0; i < n; i++) {
        if (v == *func_0209ae60(c->list, i)) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset
