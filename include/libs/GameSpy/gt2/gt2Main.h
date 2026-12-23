#ifndef LIBS_GAMESPY_GT2_GT2MAIN_H
#define LIBS_GAMESPY_GT2_GT2MAIN_H

#include <nitro/types.h>
#include "base.h"

typedef struct Conn_020ad554 Conn_020ad554;
typedef struct UnkStruct_020ad644 UnkStruct_020ad644;
typedef struct UnkStruct_020ad644_ctx UnkStruct_020ad644_ctx;
typedef struct UnkStruct_020ad734 UnkStruct_020ad734;

struct Conn_020ad554 {
    u8 pad0[0xc];
    s32 state;
    u8 pad10[0x18 - 0x10];
    s32 result;
    u8 pad1c[0x20 - 0x1c];
    s32 f20;
    s32 busy;
};

struct UnkStruct_020ad734 {
    u8 pad0[0xc];
    s32 state;
};

struct UnkStruct_020ad644_ctx { u8 pad0[0x40]; s32 mode; s32 extra; };

struct UnkStruct_020ad644 {
    u8 pad0[8];
    UnkStruct_020ad644_ctx *ctx;
    s32 state;
    u8 pad10[0x98 - 0x10];
    s32 list98;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sIsClosingAll_gt2Main[];

s32 gt2CreateSocket(void *out, const char *host, s32 sz1, s32 sz2, s32 a4);
void gt2CloseSocket(s32 p0);
void gt2Think(s32 p0);
void gt2Listen(void);
void gt2Accept(void);
void gt2Reject(void);
int gt2Connect(void *ctx, Conn_020ad554 **out, const char *url, s32 a3, s32 a4, s32 a5, s32 a6, BOOL block);
s32 gt2Send(UnkStruct_020ad644 *o, u8 *data, s32 len, s32 a3);
void gt2Ping(void);
void gt2CloseConnectionHard(s32 p0);
void gt2CloseAllConnectionsHardMap(u8 *p0);
void gt2CloseAllConnectionsHard(u8 *p0);
s32 gt2GetConnectionState(UnkStruct_020ad734 *p);
s32 gt2GetRemoteIP(u8 *p0);
s32 gt2GetRemotePort(u8 *p0);
s32 gt2GetLocalIP(u8 *p0);
s32 gt2GetLocalPort(u8 *p0);
s32 gt2GetOutgoingBufferSize(u8 *p0);
s32 gt2GetOutgoingBufferFreeSpace(u8 *p0);
s32 gt2GetSocketSOCKET(u8 *p0);
void gt2SetUnrecognizedMessageCallback(u8 *p0, s32 p1);
void gt2SetConnectionData(u8 *p0, s32 p1);
s32 gt2GetConnectionData(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GT2_GT2MAIN_H */
