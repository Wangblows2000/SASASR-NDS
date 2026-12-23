#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *list;
} UnkCtx_020b366c;

s32 ArrayLength(void *list);
u32 *ArrayNth(void *list, s32 i);

s32 SBServerListFindServer(UnkCtx_020b366c *c, u32 v) {
    s32 n = ArrayLength(c->list);
    s32 i;
    for (i = 0; i < n; i++) {
        if (v == *ArrayNth(c->list, i)) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset
