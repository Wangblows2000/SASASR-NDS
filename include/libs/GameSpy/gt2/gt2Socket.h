#ifndef LIBS_GAMESPY_GT2_GT2SOCKET_H
#define LIBS_GAMESPY_GT2_GT2SOCKET_H

#include <nitro/types.h>
#include "base.h"

typedef struct GTI2Connection GTI2Connection;
typedef struct GTI2Socket GTI2Socket;
typedef struct UnkStruct_020aebc8 UnkStruct_020aebc8;
typedef struct UnkStruct_020aebdc UnkStruct_020aebdc;
typedef struct UnkStruct_020aec04 UnkStruct_020aec04;
typedef struct UnkStruct_020aef28 UnkStruct_020aef28;
typedef struct UnkStruct_020aef28_ctx UnkStruct_020aef28_ctx;
typedef struct UnkStruct_020af11c UnkStruct_020af11c;
typedef struct UnkStruct_020af148 UnkStruct_020af148;

typedef void *GT2Socket;

typedef void (*gt2SocketErrorCallback)(GT2Socket socket);

struct UnkStruct_020aebdc {
    s32 a;
    u16 b;
};

struct UnkStruct_020aebc8 {
    u32 a;
    u16 b;
};

struct UnkStruct_020af148 { u8 pad0[0x10]; s32 list; };

struct UnkStruct_020aef28_ctx { u8 pad0[0xc]; s32 table; s32 list; };

struct UnkStruct_020aef28 {
    u8 pad0[8];
    UnkStruct_020aef28_ctx *ctx;
    s32 state;    /* 0x0c */
    u8 pad10[4];
    s32 unk14;
    u8 pad18[0x24 - 0x18];
    s32 depth;    /* 0x24 */
};

struct UnkStruct_020af11c { u8 pad0[0xc]; s32 table; };

struct UnkStruct_020aec04 { u8 pad0[0xc]; s32 table; };

#ifdef __cplusplus
extern "C" {
#endif

u32 gti2ConnectionHash(UnkStruct_020aebc8 **pp, u32 n);
s32 gti2ConnectionCompare(UnkStruct_020aebdc **pa, UnkStruct_020aebdc **pb);
void gti2ConnectionFree(u8 *p0);
GTI2Connection *gti2SocketFindConnection(UnkStruct_020aec04 *c, s32 id, u16 port);
s32 gti2CreateSocket(GTI2Socket **out, const char *host, s32 sz1, s32 sz2, s32 a4, s32 mode);
void gti2CloseSocket(u8 *p0);
void gti2Listen(u8 *p0, s32 p1);
void gti2AllocateConnection(void);
s32 gti2NewSocketConnection(GTI2Socket *m, void **out, u32 addr, u16 port);
void gti2FreeSocketConnection(UnkStruct_020aef28 *o);
BOOL gti2SocketSend(GTI2Socket *o, u32 addr, u16 port, void *data, s32 len);
s32 gti2SocketConnectionsThinkMap(u8 *p0, u8 *p1);
BOOL gti2SocketConnectionsThink(UnkStruct_020af11c *c);
void gti2FreeClosedConnections(UnkStruct_020af148 *c);
void gti2SocketError(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GT2_GT2SOCKET_H */
