#ifndef LIBS_GAMESPY_GT2_GT2MESSAGE_H
#define LIBS_GAMESPY_GT2_GT2MESSAGE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/gt2/gt2Buffer.h"
#include "libs/GameSpy/gt2/gt2Socket.h"
#include "libs/GameSpy/types.h"

typedef struct GT2ConnectionCallbacks GT2ConnectionCallbacks;
typedef struct GTI2Buffer GTI2Buffer;
typedef struct GTI2Connection GTI2Connection;
typedef struct GTI2IncomingBufferMessage GTI2IncomingBufferMessage;
typedef struct GTI2OutgoingBufferMessage GTI2OutgoingBufferMessage;
typedef struct GTI2Socket GTI2Socket;
typedef struct SOCHostEnt SOCHostEnt;
typedef struct UnkStruct_020ad82c UnkStruct_020ad82c;
typedef struct UnkStruct_020ada84 UnkStruct_020ada84;
typedef struct UnkStruct_020ada84_k UnkStruct_020ada84_k;
typedef struct UnkStruct_020adda0 UnkStruct_020adda0;
typedef struct UnkStruct_020ade6c UnkStruct_020ade6c;
typedef struct UnkStruct_020ae0c8 UnkStruct_020ae0c8;
typedef struct UnkStruct_020ae0c8_ctx UnkStruct_020ae0c8_ctx;
typedef struct UnkStruct_020ae510 UnkStruct_020ae510;
typedef struct UnkStruct_020ae558 UnkStruct_020ae558;
typedef struct UnkStruct_020ae558_ctx UnkStruct_020ae558_ctx;
typedef struct UnkStruct_020ae64c UnkStruct_020ae64c;
typedef struct UnkStruct_020ae690 UnkStruct_020ae690;
typedef struct UnkStruct_020ae690_ctx UnkStruct_020ae690_ctx;
typedef struct UnkStruct_020ae6dc UnkStruct_020ae6dc;
typedef struct UnkStruct_020ae6dc_ctx UnkStruct_020ae6dc_ctx;
typedef struct UnkStruct_020ae744 UnkStruct_020ae744;
typedef struct UnkStruct_020ae744_ctx UnkStruct_020ae744_ctx;
typedef struct UnkStruct_020ae79c UnkStruct_020ae79c;
typedef struct UnkStruct_020ae79c_ctx UnkStruct_020ae79c_ctx;
typedef struct UnkStruct_020ae7dc UnkStruct_020ae7dc;
typedef struct UnkStruct_020ae7dc_ctx UnkStruct_020ae7dc_ctx;
typedef struct UnkStruct_020ae830 UnkStruct_020ae830;
typedef struct UnkStruct_020ae830_ctx UnkStruct_020ae830_ctx;
typedef struct UnkStruct_020ae870 UnkStruct_020ae870;
typedef struct UnkStruct_020ae870_ctx UnkStruct_020ae870_ctx;
typedef struct UnkStruct_020ae8b0 UnkStruct_020ae8b0;
typedef struct UnkStruct_020ae8b0_ctx UnkStruct_020ae8b0_ctx;
typedef struct UnkStruct_020ae968 UnkStruct_020ae968;
typedef struct UnkStruct_020ae968_ctx UnkStruct_020ae968_ctx;
typedef struct UnkStruct_020ae9d8 UnkStruct_020ae9d8;
typedef struct UnkStruct_020ae9d8_ctx UnkStruct_020ae9d8_ctx;
typedef struct UnkStruct_020aea58 UnkStruct_020aea58;
typedef struct UnkStruct_020aea58_ctx UnkStruct_020aea58_ctx;
typedef struct UnkStruct_020aeb58 UnkStruct_020aeb58;
typedef struct UnkStruct_020aeb58_ctx UnkStruct_020aeb58_ctx;
typedef struct UnkSub_020ade6c UnkSub_020ade6c;
typedef struct bucketset_s bucketset_s;
typedef struct statsgame_s statsgame_s;

#define GTI2_MAGIC_STRING       "\xFE\xFE"  /* 02111720 */
#define GTI2_MAGIC_STRING_LEN   2
#define GTI2_PING_TIME_WORD     "time"      /* 02111718 (ours) */
#define GTI2_CHALLENGE_LEN      32
#define GTI2_RESPONSE_LEN       32
#define GTI2_MESSAGE_HEADER_LEN 7           /* (ours) magic 2, type 1, serial number 2, expected serial number 2 */
#define GTI2_STACK_RECV_BUFFER_SIZE 1500    /* gti2ReceiveMessages */
#define GTI2_DEFAULT_BUFFER_SIZE 0x10000    /* (ours) if gt2CreateSocket gets size 0 */
#define GTI2_SERVER_TIMEOUT     60000       /* ms, attempt not finished on the server side */
#define GTI2_RESEND_TIME        1000        /* ms */
#define GTI2_PENDING_ACK_TIME   100         /* ms */
#define GTI2_KEEP_ALIVE_TIME    30000       /* ms */

typedef enum bucket_t {
    bt_int = 0,
    bt_float = 1,
    bt_string = 2
} bucket_t;

typedef enum reqtype_t {
    rt_authcb = 0,
    rt_getdatacb = 1,
    rt_savedatacb = 2,
    rt_getpidcb = 3
} reqtype_t;

typedef enum GT2CloseReason {
    GT2LocalClose = 0,
    GT2RemoteClose = 1,
    GT2CommunicationError = 2,
    GT2SocketError = 3,
    GT2NotEnoughMemory = 4
} GT2CloseReason;

typedef enum GTI2ConnectionState {
    GTI2AwaitingServerChallenge = 0,
    GTI2AwaitingAcceptance = 1,
    GTI2AwaitingClientChallenge = 2,
    GTI2AwaitingClientResponse = 3,
    GTI2AwaitingAcceptReject = 4,
    GTI2Connected = 5,
    GTI2Closing = 6,
    GTI2Closed = 7
} GTI2ConnectionState;

typedef enum GTI2MessageType {
    GTI2MsgAppReliable = 0,
    GTI2MsgClientChallenge = 1,
    GTI2MsgServerChallenge = 2,
    GTI2MsgClientResponse = 3,
    GTI2MsgAccept = 4,
    GTI2MsgReject = 5,
    GTI2MsgClose = 6,
    GTI2MsgKeepAlive = 7,
    GTI2MsgAck = 100,
    GTI2MsgNack = 101,
    GTI2MsgPing = 102,
    GTI2MsgPong = 103,
    GTI2MsgClosed = 104
} GTI2MessageType;

typedef enum GTI2ProtocolType {
    GTI2UdpProtocol = 0,
    GTI2VdpProtocol = 2,
    GTI2AdHocProtocol = 3
} GTI2ProtocolType;

typedef s32 GT2Bool;

typedef u32 gsi_time;

struct GTI2Connection {
    /* 000 */ u32 ip;  /* remote address, network byte order */
    /* 004 */ u16 port;  /* remote port, host byte order */
    /* 006 */ u8 pad_6[2];
    /* 008 */ GT2Socket socket;
    /* 00c */ s32 state;  /* GTI2ConnectionState */
    /* 010 */ GT2Bool initiated;  /* this side called gt2Connect */
    /* 014 */ GT2Bool freeAtAcceptReject;  /* closed while the application still has to accept or reject */
    /* 018 */ s32 connectionResult;  /* GT2Result given to the connected callback */
    /* 01c */ gsi_time startTime;
    /* 020 */ gsi_time timeout;  /* ms for the attempt, 0 = none */
    /* 024 */ s32 callbackLevel;  /* running user callbacks, also raised by a blocking gt2Connect */
    /* 028 */ GT2ConnectionCallbacks callbacks;
    /* 038 */ char *initialMessage;  /* sent with the client response, then freed */
    /* 03c */ s32 initialMessageLen;
    /* 040 */ void *data;  /* gt2SetConnectionData */
    /* 044 */ GTI2Buffer incomingBuffer;
    /* 050 */ GTI2Buffer outgoingBuffer;
    /* 05c */ void *incomingBufferMessages;  /* DArray of GTI2IncomingBufferMessage, sorted by serial number */
    /* 060 */ void *outgoingBufferMessages;  /* DArray of GTI2OutgoingBufferMessage */
    /* 064 */ u16 serialNumber;  /* of the next message to send */
    /* 066 */ u16 expectedSerialNumber;  /* of the next message to receive */
    /* 068 */ u8 response[GTI2_RESPONSE_LEN];  /* answer expected from the peer */
    /* 088 */ gsi_time lastSend;
    /* 08c */ gsi_time challengeTime;  /* send time of the server challenge, start of the latency */
    /* 090 */ GT2Bool pendingAck;
    /* 094 */ gsi_time pendingAckTime;
    /* 098 */ void *sendFilters;  /* DArray of gt2SendFilterCallback */
    /* 09c */ void *receiveFilters;  /* DArray of gt2ReceiveFilterCallback */
};

struct GTI2IncomingBufferMessage {
    /* 000 */ s32 start;  /* offset in incomingBuffer */
    /* 004 */ s32 len;
    /* 008 */ s32 type;  /* GTI2MessageType */
    /* 00c */ u16 serialNumber;
    /* 00e */ u8 pad_e[2];
};

struct GTI2OutgoingBufferMessage {
    /* 000 */ s32 start;  /* offset in outgoingBuffer */
    /* 004 */ s32 len;
    /* 008 */ u16 serialNumber;
    /* 00a */ u8 pad_a[2];
    /* 00c */ gsi_time lastSend;
};

typedef void (*gt2ConnectAttemptCallback)(GT2Socket socket, GT2Connection connection, u32 ip, u16 port, s32 latency, u8 *message, s32 len);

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

struct SOCHostEnt {
    /* 000 */ char *name;  /* copy of the request, 02121cd4 */
    /* 004 */ char **aliases;  /* always NULL */
    /* 008 */ s16 addrType;  /* SOC_AF_INET */
    /* 00a */ s16 length;  /* 4 */
    /* 00c */ u8 **addrList;  /* {&address, NULL}, 02121c64 */
};

struct bucketset_s {
    /* 000 */ void *buckets;  /* HashTable of bucket */
};

struct statsgame_s {
    /* 000 */ u8 unk_0[0xc];
    /* 00c */ u8 pad_c[0x4];
    /* 010 */ u8 unk_10[0x1c - 0x10];
    /* 01c */ void *playerNumbers;  /* DArray of s32: player number -> number used in the keys (ours) */
    /* 020 */ void *teamNumbers;  /* DArray of s32: team number -> number used in the keys (ours) */
};

typedef void (*PersAuthCallbackFn)(s32 localid, s32 profileid, s32 authenticated, const char *errmsg, void *instance);

typedef void (*PersDataCallbackFn)(s32 localid, s32 profileid, s32 type, s32 index, s32 success, s32 modified, const char *data, s32 len, void *instance);

typedef void (*PersDataSaveCallbackFn)(s32 localid, s32 profileid, s32 type, s32 index, s32 success, s32 modified, void *instance);

typedef void (*ProfileIDCallbackFn)(s32 localid, s32 profileid, s32 success, void *instance);

typedef void (*gt2ReceivedCallback)(GT2Connection connection, u8 *message, s32 len, GT2Bool reliable);

typedef void (*gt2ClosedCallback)(GT2Connection connection, GT2CloseReason reason);

typedef void (*gt2PingCallback)(GT2Connection connection, s32 latency);

typedef void (*gt2SendFilterCallback)(GT2Connection connection, s32 filterID, const u8 *message, s32 len, GT2Bool reliable);

typedef void (*gt2ReceiveFilterCallback)(GT2Connection connection, s32 filterID, u8 *message, s32 len, GT2Bool reliable);

struct UnkStruct_020ae510 { u8 pad0[0x58]; s32 unk58; u8 pad5c[4]; s32 list; };

struct UnkStruct_020ae558_ctx { u8 pad0[0x40]; s32 mode; s32 hdrLen; };

struct UnkStruct_020ae558 {
    u8 pad0[8];
    UnkStruct_020ae558_ctx *ctx;
    u8 padc[0x50 - 0xc];
    u8 buf[0x14];   /* 0x50 */
    u16 seq64;      /* 0x64 */
    u16 seq66;      /* 0x66 */
};

struct UnkStruct_020ada84_k { u8 b[0x20]; };

struct UnkStruct_020ada84 {
    s32 unk0;
    u16 unk4;
    u8 pad6[2];
    GTI2Socket *ctx;
    s32 state;
    u8 pad10[0x68 - 0x10];
    UnkStruct_020ada84_k key;
    u8 pad88[4];
    s32 start;    /* 0x8c */
};

struct UnkStruct_020ad82c {
    u8 pad0[0x50];
    u8 sub50[8];
    s32 unk58;
    u8 pad5c[4];
    s32 list;     /* 0x60 */
};

struct UnkSub_020ade6c {
    u8 pad0[0x40];
    s32 f40;
    s32 f44;
};

struct UnkStruct_020ade6c {
    u8 pad0[8];
    UnkSub_020ade6c *f8;
    u8 pad0c[0x5a];
    u16 f66;
};

struct UnkStruct_020ae0c8_ctx { u8 pad0[0x44]; s32 hdrLen; };

struct UnkStruct_020ae0c8 { u8 pad0[8]; UnkStruct_020ae0c8_ctx *ctx; };

struct UnkStruct_020adda0 { u8 pad0[0x44]; u8 sub44[0x5c - 0x44]; s32 list; };

struct UnkStruct_020aeb58_ctx { u8 pad0[0x44]; s32 hdrLen; };

struct UnkStruct_020aeb58 {
    u8 pad0[8];
    UnkStruct_020aeb58_ctx *ctx;
    u8 padc[0x50 - 0xc];
    u8 *bufBase;   /* 0x50 */
    u8 pad54[0x66 - 0x54];
    u16 seq66;
    u8 pad68[0x88 - 0x68];
    s32 unk88;
    s32 unk8c;
};

struct UnkStruct_020ae79c_ctx { u8 pad0[0x44]; s32 hdrLen; };

struct UnkStruct_020ae79c { u8 pad0[8]; UnkStruct_020ae79c_ctx *ctx; u8 padc[0x50 - 0xc]; u8 buf[0x38]; s32 unk88; s32 unk8c; };

struct UnkStruct_020ae968_ctx { u8 pad0[0x40]; s32 mode; };

struct UnkStruct_020ae968 {
    u8 pad0[8];
    UnkStruct_020ae968_ctx *ctx;
    u8 padc[0x66 - 0xc];
    u16 seq66;
    u8 pad68[0x90 - 0x68];
    s32 unk90;
};

struct UnkStruct_020ae64c { u8 pad0[0x50]; u8 buf[0x14]; };

struct UnkStruct_020ae8b0_ctx { u8 pad0[0x40]; s32 mode; s32 hdrLen; };

struct UnkStruct_020ae8b0 {
    u8 pad0[8];
    UnkStruct_020ae8b0_ctx *ctx;
    u8 padc[0x50 - 0xc];
    u8 *bufBase;   /* 0x50 */
    s32 unk54;
    s32 bufPos;    /* 0x58 */
};

struct UnkStruct_020ae690_ctx { u8 pad0[0x44]; s32 hdrLen; };

struct UnkStruct_020ae690 { u8 pad0[8]; UnkStruct_020ae690_ctx *ctx; u8 padc[0x50 - 0xc]; u8 buf[0x14]; };

struct UnkStruct_020ae744_ctx { u8 pad0[0x44]; s32 hdrLen; };

struct UnkStruct_020ae744 { u8 pad0[8]; UnkStruct_020ae744_ctx *ctx; u8 padc[0x50 - 0xc]; u8 buf[0x38]; s32 unk88; s32 unk8c; };

struct UnkStruct_020ae830_ctx { u8 pad0[0x44]; s32 hdrLen; };

struct UnkStruct_020ae830 { u8 pad0[8]; UnkStruct_020ae830_ctx *ctx; u8 padc[0x50 - 0xc]; u8 buf[0x38]; s32 unk88; s32 unk8c; };

struct UnkStruct_020ae870_ctx { u8 pad0[0x44]; s32 hdrLen; };

struct UnkStruct_020ae870 { u8 pad0[8]; UnkStruct_020ae870_ctx *ctx; u8 padc[0x50 - 0xc]; u8 buf[0x38]; s32 unk88; s32 unk8c; };

struct UnkStruct_020ae9d8_ctx { u8 pad0[0x40]; s32 mode; };

struct UnkStruct_020ae9d8 { u8 pad0[8]; UnkStruct_020ae9d8_ctx *ctx; };

struct UnkStruct_020aea58_ctx { u8 pad0[0x40]; s32 mode; };

struct UnkStruct_020aea58 { u8 pad0[8]; UnkStruct_020aea58_ctx *ctx; };

struct UnkStruct_020ae7dc_ctx { u8 pad0[0x44]; s32 hdrLen; };

struct UnkStruct_020ae7dc { u8 pad0[8]; UnkStruct_020ae7dc_ctx *ctx; u8 padc[0x50 - 0xc]; u8 buf[0x38]; s32 unk88; s32 unk8c; };

struct UnkStruct_020ae6dc_ctx { u8 pad0[0x44]; s32 hdrLen; };

struct UnkStruct_020ae6dc { u8 pad0[8]; UnkStruct_020ae6dc_ctx *ctx; u8 padc[0x50 - 0xc]; u8 buf[0x38]; s32 unk88; s32 unk8c; };

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_02111718[];
extern u8 data_02111720[];

u32 gti2UShortFromBuffer(const u8 *data, s32 i);
void gti2UShortToBuffer(s32 p0, s32 p1, s32 p2);
s32 gti2SNDiff(s32 p0, s32 p1);
BOOL gti2ConnectionError(GTI2Connection *o, s32 reason, s32 a2);
void gti2ConnectionCommunicationError(s32 p0);
s32 gti2ConnectionMemoryError(s32 p0);
BOOL gti2HandleESN(UnkStruct_020ad82c *o, s32 seq);
BOOL gti2HandleAppUnreliable(GTI2Connection *o, s32 a1, s32 a2);
BOOL gti2HandleAppReliable(GTI2Connection *o, s32 a1, s32 a2);
BOOL gti2HandleClientChallenge(GTI2Connection *o, const u8 *data, s32 len);
BOOL gti2HandleServerChallenge(GTI2Connection *o, const u8 *data, s32 len);
BOOL gti2HandleClientResponse(UnkStruct_020ada84 *o, const u8 *data, s32 len);
s32 gti2HandleAccept(u8 *p0);
s32 gti2HandleReject(u8 *p0, s32 p1, s32 p2);
s32 gti2HandleClose(u8 *p0);
BOOL gti2DeliverReliableMessage(GTI2Connection *o, s32 type, const u8 *data, s32 len);
void gti2IncomingBufferMessageCompare(u8 *p0, u8 *p1);
BOOL gti2BufferIncomingMessage(GTI2Connection *o, u32 data, u16 seq, u32 src, s32 len, BOOL *out);
void gti2RemoveIncomingMessage(UnkStruct_020adda0 *o, GTI2IncomingBufferMessage *e, s32 idx);
BOOL gti2DeliverBufferedMessages(GTI2Connection *o);
void gti2SetPendingAck(s32 p0);
BOOL gti2HandleReliableMessage(UnkStruct_020ade6c *o, s32 type, u8 *buf, s32 len);
s32 gti2HandleAck(s32 p0, s32 p1, s32 p2);
BOOL gti2HandleNack(GTI2Connection *o, const u8 *data, s32 len);
void gti2HandlePing(void);
BOOL gti2HandlePong(GTI2Connection *o, const u8 *data, s32 len);
s32 gti2HandleClosed(u8 *p0);
BOOL gti2HandleUnreliableMessage(UnkStruct_020ae0c8 *o, s32 type, const u8 *data, s32 len);
BOOL gti2HandleMessage(GTI2Socket *s, u8 *msg, s32 len, u32 ip, u16 port);
BOOL gti2HandleConnectionReset(GTI2Socket *c, s32 a1, s32 a2);
BOOL gti2HandleHostUnreachable(GTI2Socket *c, u32 ip, u16 port, s32 flag);
BOOL gti2ReceiveMessages(GTI2Socket *o);
BOOL gti2AddOutgoingMessage(UnkStruct_020ae510 *o, u16 seq, s32 len);
BOOL gti2BeginReliableMessage(UnkStruct_020ae558 *o, s32 type, s32 total, BOOL *dropped);
s32 gti2EndReliableMessage(u8 *p0);
BOOL gti2SendAppReliable(UnkStruct_020ae64c *o, const void *data, s32 len);
BOOL gti2SendClientChallenge(UnkStruct_020ae690 *o, const void *key);
BOOL gti2SendServerChallenge(UnkStruct_020ae6dc *o, const void *a, const void *b);
BOOL gti2SendClientResponse(UnkStruct_020ae744 *o, const void *key, const void *data, s32 len);
BOOL gti2SendAccept(UnkStruct_020ae79c *o);
BOOL gti2SendReject(UnkStruct_020ae7dc *o, const void *data, s32 len);
BOOL gti2SendClose(UnkStruct_020ae830 *o);
BOOL gti2SendKeepAlive(UnkStruct_020ae870 *o);
BOOL gti2SendAppUnreliable(UnkStruct_020ae8b0 *o, const u8 *data, s32 len);
BOOL gti2SendAck(UnkStruct_020ae968 *o);
BOOL gti2SendNack(UnkStruct_020ae9d8 *o, u16 lo, u16 hi);
BOOL gti2SendPing(UnkStruct_020aea58 *o);
void gti2SendPong(s32 p0, u8 *p1, s32 p2);
void gti2SendClosed(u8 *p0);
BOOL gti2SendClosedOnSocket(GTI2Socket *o, u32 addr, u16 port);
BOOL gti2ResendMessage(UnkStruct_020aeb58 *o, GTI2OutgoingBufferMessage *e);
void gti2Send(s32 p0, s32 p1, s32 p2, s32 p3);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GT2_GT2MESSAGE_H */
