#ifndef W36_HT_H
#define W36_HT_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W36HtConn W36HtConn;
typedef struct W36HtReq W36HtReq;

struct W36HtConn {
    u8 pad0[0x14];
    s32 pendingFree;
    u8 pad18[0x1c - 0x18];
    s32 busy;
    s32 (*onData)(W36HtConn *o, W36HtReq *r, s32 a2, s32 a3, s32 x, s32 y, s32 z);
    void (*onEvent)(W36HtConn *o);
};

struct W36HtReq {
    u8 pad0[0x8];
    W36HtConn *conn;
    u8 padc[0x18 - 0xc];
    s32 state;
    u8 pad1c[0x24 - 0x1c];
    s32 busy;
    void (*cb)(W36HtReq *r, s32 a1, s32 a2, s32 a3);
    void (*cb2)(W36HtReq *r, s32 a1, s32 a2, s32 a3);
    void (*cb3)(W36HtReq *r, s32 a1);
    void (*cb4)(W36HtReq *r, s32 a1);
};

void gti2CloseSocket(W36HtConn *o);

#ifdef __cplusplus
}
#endif
#endif
