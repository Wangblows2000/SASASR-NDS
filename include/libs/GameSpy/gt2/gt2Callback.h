#ifndef LIBS_GAMESPY_GT2_GT2CALLBACK_H
#define LIBS_GAMESPY_GT2_GT2CALLBACK_H

#include <nitro/types.h>
#include "base.h"

typedef struct GTI2Connection GTI2Connection;
typedef struct GTI2Socket GTI2Socket;
typedef struct UnkStruct_020acfc0 UnkStruct_020acfc0;
typedef struct UnkStruct_020ad040 UnkStruct_020ad040;
typedef struct W36HtConn W36HtConn;
typedef struct W36HtReq W36HtReq;

struct W36HtReq {
    u8 pad0[0x8];
    GTI2Socket *conn;
    u8 padc[0x18 - 0xc];
    s32 state;
    u8 pad1c[0x24 - 0x1c];
    s32 busy;
    void (*cb)(W36HtReq *r, s32 a1, s32 a2, s32 a3);
    void (*cb2)(W36HtReq *r, s32 a1, s32 a2, s32 a3);
    void (*cb3)(W36HtReq *r, s32 a1);
    void (*cb4)(W36HtReq *r, s32 a1);
};

struct W36HtConn {
    u8 pad0[0x14];
    s32 pendingFree;
    u8 pad18[0x1c - 0x18];
    s32 busy;
    s32 (*onData)(W36HtConn *o, GTI2Connection *r, s32 a2, s32 a3, s32 x, s32 y, s32 z);
    void (*onEvent)(W36HtConn *o);
};

struct UnkStruct_020ad040 {
    u8 pad0[8];
    GTI2Socket *ctx;     /* 0x08 */
    u8 padc[0x24 - 0xc];
    s32 depth;       /* 0x24 */
    u8 pad28[0x98 - 0x28];
    s32 handler98;
    s32 handler;     /* 0x9c */
};

struct UnkStruct_020acfc0 {
    u8 pad0[8];
    GTI2Socket *ctx;     /* 0x08 */
    u8 padc[0x24 - 0xc];
    s32 depth;       /* 0x24 */
    u8 pad28[0x98 - 0x28];
    s32 handler;     /* 0x98 */
};

#ifdef __cplusplus
extern "C" {
#endif

BOOL gti2SocketErrorCallback(GTI2Socket *o);
BOOL gti2ConnectAttemptCallback(W36HtConn *o, GTI2Connection *r, s32 a2, s32 a3, s32 x, s32 y, s32 z);
BOOL gti2ConnectedCallback(W36HtReq *r, s32 a1, s32 a2, s32 a3);
BOOL gti2ReceivedCallback(W36HtReq *r, s32 a1, s32 a2, s32 a3);
BOOL gti2ClosedCallback(W36HtReq *r, s32 a1);
BOOL gti2PingCallback(W36HtReq *r, s32 a1);
BOOL gti2SendFilterCallback(UnkStruct_020acfc0 *o, s32 a1, s32 a2, s32 a3, s32 a4);
BOOL gti2ReceiveFilterCallback(UnkStruct_020ad040 *o, s32 a1, s32 a2, s32 a3, s32 a4);
BOOL gti2DumpCallback(GTI2Socket *c, GTI2Connection *o, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
BOOL gti2UnrecognizedMessageCallback(GTI2Socket *c, s32 a1, s32 a2, s32 a3, s32 a4, float *out);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GT2_GT2CALLBACK_H */
