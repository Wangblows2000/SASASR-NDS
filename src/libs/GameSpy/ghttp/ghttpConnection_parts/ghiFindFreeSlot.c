#include <nitro/types.h>
#include "base.h"

typedef struct GTI2Socket GTI2Socket;
typedef struct W34GReqTab_ghiFindFreeSlot W34GReqTab_ghiFindFreeSlot;

typedef void *GT2Connection;

typedef void *GT2Socket;

typedef s32 SOCKET;

typedef s32 GT2Bool;

typedef void (*gt2ConnectAttemptCallback)(GT2Socket socket, GT2Connection connection, u32 ip, u16 port, s32 latency, u8 *message, s32 len);

typedef void (*gt2SocketErrorCallback)(GT2Socket socket);

typedef void (*gt2DumpCallback)(GT2Socket socket, GT2Connection connection, u32 ip, u16 port, GT2Bool reset, const u8 *message, s32 len);

typedef GT2Bool (*gt2UnrecognizedMessageCallback)(GT2Socket socket, u32 ip, u16 port, u8 *message, s32 len);

struct GTI2Socket {
    /* 000 */ SOCKET socket;
    /* 004 */ u32 ip;  /* own address from getsockname, network byte order */
    /* 008 */ u16 port;  /* own port, host byte order */
    /* 00a */ u8 pad_a[2];
    /* 00c */ void *connections;  /* HashTable of GTI2Connection *, 32 buckets */
    /* 010 */ void *closedConnections;  /* DArray of GTI2Connection *, its free function deletes the connection */
    /* 014 */ GT2Bool close;  /* close when callbackLevel is 0 again */
    /* 018 */ GT2Bool error;  /* gti2SocketError was called */
    /* 01c */ s32 callbackLevel;  /* running user callbacks */
    /* 020 */ gt2ConnectAttemptCallback connectAttemptCallback;  /* NULL = not listening */
    /* 024 */ gt2SocketErrorCallback socketErrorCallback;
    /* 028 */ gt2DumpCallback sendDumpCallback;
    /* 02c */ gt2DumpCallback receiveDumpCallback;
    /* 030 */ gt2UnrecognizedMessageCallback unrecognizedMessageCallback;
    /* 034 */ s32 unk_34;  /* not used here; user data in the public type */
    /* 038 */ s32 outgoingBufferSize;  /* size of the outgoing buffer of new connections */
    /* 03c */ s32 incomingBufferSize;
    /* 040 */ s32 protocolType;  /* GTI2ProtocolType, always 0 in this game */
    /* 044 */ s32 protocolOffset;  /* bytes in front of the magic: 0, 2 for VDP */
    /* 048 */ s32 unk_48;  /* not used here; broadcast flag in the public type */
};

struct W34GReqTab_ghiFindFreeSlot {
    s32 count;          /* 0x00 */
    s32 active;         /* 0x04 */
    s32 unk8;           /* 0x08 */
    GTI2Socket **reqs;     /* 0x0c */
};

/* sGhiConnectionTable: request table */

extern W34GReqTab_ghiFindFreeSlot sGhiConnectionTable;

void *gsimalloc(u32 size);
void *gsirealloc(void *p, u32 size);
void gsifree(void *p);

#pragma thumb on

s32 ghiFindFreeSlot(void) {
    s32 i;
    s32 old;
    s32 newCount;
    GTI2Socket **p;
    for (i = 0; i < sGhiConnectionTable.count; i++) {
        if (sGhiConnectionTable.reqs[i]->socket == 0) {
            return i;
        }
    }
    old = sGhiConnectionTable.count;
    newCount = old + 4;
    p = (GTI2Socket **)gsirealloc(sGhiConnectionTable.reqs, newCount * 4);
    if (p == 0) {
        return -1;
    }
    sGhiConnectionTable.reqs = p;
    for (i = old; i < newCount; i++) {
        sGhiConnectionTable.reqs[i] = (GTI2Socket *)gsimalloc(0x1b4);
        if (sGhiConnectionTable.reqs[i] == 0) {
            for (i--; i >= old; i--) {
                gsifree(sGhiConnectionTable.reqs[i]);
            }
            return -1;
        }
        sGhiConnectionTable.reqs[i]->socket = 0;
    }
    sGhiConnectionTable.count = newCount;
    return old;
}

#pragma thumb reset
