#ifndef W43_RND_H
#define W43_RND_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct W43Mtx22 {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 tx;
    s32 ty;
} W43Mtx22;

typedef struct W43RndCb {
    u8 pad0[0x34];
    BOOL (*begin)(u32 p, W43Mtx22 *m, struct W43RndCb *cb);
    void (*end)(void *r, struct W43RndCb *cb, u32 p, W43Mtx22 *m);
    void (*draw)(void *r, struct W43RndCb *cb, u32 p, W43Mtx22 *m);
} W43RndCb;

typedef struct W43Renderer {
    u8 pad0[0x74];
    W43RndCb *cb;
} W43Renderer;

typedef struct W43RndState {
    u16 stackTop;
    u16 count;
    u32 flag;
    W43Renderer *rnd;
    u32 idx;
} W43RndState;

typedef struct W43TmpMtx {
    u8 pad0[0x18];
    s32 tx;
    s32 ty;
} W43TmpMtx;

extern W43RndState currentMtxCachePos_;
extern W43Mtx22 mtxStack_[];
extern W43TmpMtx firstSRTransformedMtxIdx_;
extern W43Mtx22 mtxI_;

#ifdef __cplusplus
}
#endif

#endif
