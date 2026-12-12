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

BOOL func_020a9d04(u8 **p, u32 id, Item_020a8388 **out);
void *func_0209c67c(u32 size);
void func_020abe88(void *p, const char *msg);
void func_020a7264(void *src, Req_020a8388 *req);
int func_020a8b54(u8 **p, u32 a, u32 b, Node_020a8388 **out, u32 c, u32 d, u32 e);
int func_020a5e08(u8 **p, Pair_020a8388 h, void *ctx, Node_020a8388 *it, s32 type);
void func_020a8c10(u8 **p, Node_020a8388 *n);
int func_020a831c(u8 **p, u32 a1, u32 a2);
int func_020a3f4c(u8 **p, BOOL block);

int func_020a8388(u8 **p, u32 id, s32 mode, BOOL block, u32 cb, u32 arg) {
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
    if (cb != 0 && use && func_020a9d04(p, id, &it) && it->f10 != 0) {
        req = func_0209c67c(0x204);
        if (req == 0) {
            func_020abe88(p, data_02110a58);
            return 1;
        }
        func_020a7264(it->f10, req);
        req->f0 = 0;
        req->f4 = id;
        pair.a = cb;
        pair.b = arg;
        r = func_020a8b54(p, 2, 0, &node, 1, cb, arg);
        if (r != 0)
            return r;
        x = node->f18;
        r = func_020a5e08(p, pair, req, node, 0);
        if (r != 0)
            return r;
        func_020a8c10(p, node);
    } else {
        r = func_020a8b54(p, 2, 0, &node, block, cb, arg);
        if (r != 0)
            return r;
        x = node->f18;
        r = func_020a831c(p, id, x);
        if (r != 0)
            return r;
    }
    if (block) {
        r = func_020a3f4c(p, x);
        if (r != 0)
            return r;
    }
    return 0;
}

#pragma thumb reset
