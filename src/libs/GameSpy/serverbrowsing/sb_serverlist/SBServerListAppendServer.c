#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *p;
} UnkItem_020b3640;

typedef struct UnkCtx_020b3640 {
    u32 f0;
    void *list;
    u8 pad8[0x480];
    void (*cb)(struct UnkCtx_020b3640 *c, s32 ev, void *p, void *arg);
    u8 pad48c[8];
    void *arg;
} UnkCtx_020b3640;

void ArrayAppend(void *list, UnkItem_020b3640 *item);

void SBServerListAppendServer(UnkCtx_020b3640 *c, UnkItem_020b3640 item) {
    ArrayAppend(c->list, &item);
    c->cb(c, 0, item.p, c->arg);
}

#pragma thumb reset
