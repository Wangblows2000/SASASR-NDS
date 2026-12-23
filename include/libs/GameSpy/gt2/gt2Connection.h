#ifndef LIBS_GAMESPY_GT2_GT2CONNECTION_H
#define LIBS_GAMESPY_GT2_GT2CONNECTION_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/types.h"

typedef struct GT2ConnectionCallbacks GT2ConnectionCallbacks;
typedef struct GTI2Connection GTI2Connection;
typedef struct UnkStruct_020ad468 UnkStruct_020ad468;
typedef struct UnkStruct_020ad468_ctx UnkStruct_020ad468_ctx;
typedef struct W37Ctx W37Ctx;

typedef enum GT2ConnectionState {
    GT2Connecting = 0,
    GT2Connected = 1,
    GT2Closing = 2,
    GT2Closed = 3
} GT2ConnectionState;

typedef void (*gt2ConnectedCallback)(GT2Connection connection, GT2Result result, u8 *message, s32 len);

struct UnkStruct_020ad468_ctx { u8 pad0[0xc]; s32 listc; s32 list10; };

struct UnkStruct_020ad468 { u8 pad0[8]; UnkStruct_020ad468_ctx *ctx; s32 state; };

struct W37Ctx {
    u8 pad0[0xc];
    s32 unkc;      /* 0x0c */
    u8 pad10[4];
    s32 unk14;     /* 0x14 */
    u8 pad18[4];
    s32 depth;     /* 0x1c */
    u8 pad20[8];
    void *cb28;    /* 0x28 */
    void *cb2c;    /* 0x2c */
    void *cb30;    /* 0x30 */
    void *cb34;    /* 0x34 */
    void *buf;     /* 0x38 */
    s32 bufLen;    /* 0x3c */
};

#ifdef __cplusplus
extern "C" {
#endif

s32 gti2NewOutgoingConnection(s32 p0, u8 *p1);
s32 gti2NewIncomingConnection(s32 p0, u8 *p1);
BOOL gti2StartConnectionAttempt(W37Ctx *c, void *src, s32 len, GT2ConnectionCallbacks *cbs);
BOOL gti2AcceptConnection(GTI2Connection *c, GT2ConnectionCallbacks *cbs);
void gti2RejectConnection(W37Ctx *c, void *src, s32 len);
s32 gti2ConnectionSendData(u8 *p0, s32 p1, s32 p2);
BOOL gti2CheckTimeout(GTI2Connection *o, u32 now);
BOOL gti2SendRetries(GTI2Connection *o, u32 now);
s32 gti2CheckPendingAck(s32 p0, s32 p1);
s32 gti2CheckKeepAlive(s32 p0, s32 p1);
s32 gti2ConnectionThink(s32 p0, s32 p1);
void gti2CloseConnection(GTI2Connection *o, BOOL now);
void gti2ConnectionClosed(UnkStruct_020ad468 *o);
void gti2ConnectionCleanup(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GT2_GT2CONNECTION_H */
