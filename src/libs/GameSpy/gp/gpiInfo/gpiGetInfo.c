#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 a;
    u32 b;
} Pair_020a8388;

typedef struct {
    u8 pad0[0x10];
    void *f10;
} Item_020a8388;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} Node_020a8388;

typedef struct {
    s32 f0;
    u32 f4;
} Req_020a8388;

extern char data_02110a58[];

BOOL gpiGetProfile(u8 **p, u32 id, Item_020a8388 **out);
void *gsimalloc(u32 size);
void gpiSetErrorString(void *p, const char *msg);
void gpiInfoCacheToArg(void *src, Req_020a8388 *req);
int gpiAddOperation(u8 **p, u32 a, u32 b, Node_020a8388 **out, u32 c, u32 d, u32 e);
int gpiAddCallback(u8 **p, Pair_020a8388 h, void *ctx, Node_020a8388 *it, s32 type);
void gpiRemoveOperation(u8 **p, Node_020a8388 *n);
int gpiSendGetInfo(u8 **p, u32 a1, u32 a2);
int gpiProcess(u8 **p, BOOL block);

int gpiGetInfo(u8 **p, u32 id, s32 mode, BOOL block, u32 cb, u32 arg) {
    Item_020a8388 *it;
    Node_020a8388 *node;
    Pair_020a8388 pair;
    Req_020a8388 *req;
    u8 *o;
    BOOL use;
    s32 x;
    int r;
    o = *p;
    node = 0;
    use = FALSE;
    if (mode == 1)
        use = TRUE;
    if (*(s32 *)(o + 0x100) == 0)
        use = FALSE;
    if (cb != 0 && use && gpiGetProfile(p, id, &it) && it->f10 != 0) {
        req = gsimalloc(0x204);
        if (req == 0) {
            gpiSetErrorString(p, data_02110a58);
            return 1;
        }
        gpiInfoCacheToArg(it->f10, req);
        req->f0 = 0;
        req->f4 = id;
        pair.a = cb;
        pair.b = arg;
        r = gpiAddOperation(p, 2, 0, &node, 1, cb, arg);
        if (r != 0)
            return r;
        x = node->f18;
        r = gpiAddCallback(p, pair, req, node, 0);
        if (r != 0)
            return r;
        gpiRemoveOperation(p, node);
    } else {
        r = gpiAddOperation(p, 2, 0, &node, block, cb, arg);
        if (r != 0)
            return r;
        x = node->f18;
        r = gpiSendGetInfo(p, id, x);
        if (r != 0)
            return r;
    }
    if (block) {
        r = gpiProcess(p, x);
        if (r != 0)
            return r;
    }
    return 0;
}

#pragma thumb reset
