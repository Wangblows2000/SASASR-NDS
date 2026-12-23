#ifndef LIBS_GAMESPY_COMMON_GSUDPENGINE_H
#define LIBS_GAMESPY_COMMON_GSUDPENGINE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/gt2/gt2Socket.h"
#include "libs/GameSpy/types.h"
#include "libs/NitroSDK/os/os_mutex.h"

typedef struct GSIDebugInstance GSIDebugInstance;
typedef struct GSIResolveHostnameInfo GSIResolveHostnameInfo;
typedef struct GSUdpEngineObject GSUdpEngineObject;
typedef struct GSUdpMsgHandler GSUdpMsgHandler;
typedef struct GSUdpMsgName GSUdpMsgName;
typedef struct GSUdpRemotePeer GSUdpRemotePeer;
typedef struct OSMutex OSMutex;
typedef struct SOCKADDR SOCKADDR;
typedef struct SocPollFd SocPollFd;

#define INVALID_SOCKET (-1)
#define SOCKET_ERROR   (-1)
#define AF_INET        2
#define SOCK_STREAM    1            /* gp, http, sb */
#define SOCK_DGRAM     2            /* available check, gt2, qr2, natneg */
#define SOL_SOCKET     0xffff
#define SO_RCVBUF      0x1002
#define POLLRDNORM     0x01         /* poll events used by GSISocketSelect */
#define POLLWRNORM     0x08
#define POLLERR        0x20         /* reported as exception */
#define POLLHUP        0x40         /* counts as readable */
#define GS_CRYPT_RSA_BYTE_SIZE 128  /* block and cipher text; longest message 0x75 bytes */
#define GS_UDP_MSG_HEADER_LEN 16

typedef enum GSIDebugCategory {
    GSIDebugCat_App = 0,
    GSIDebugCat_GP = 1,
    GSIDebugCat_Peer = 2,
    GSIDebugCat_QR2 = 3,
    GSIDebugCat_SB = 4,
    GSIDebugCat_Voice = 5,
    GSIDebugCat_AD = 6,
    GSIDebugCat_NatNeg = 7,
    GSIDebugCat_HTTP = 8,
    GSIDebugCat_CDKey = 9,
    GSIDebugCat_Common = 10,
    GSIDebugCat_Count = 11
} GSIDebugCategory;

typedef enum GSIDebugType {
    GSIDebugType_Network = 0,
    GSIDebugType_File = 1,
    GSIDebugType_Memory = 2,
    GSIDebugType_State = 3,
    GSIDebugType_Misc = 4,
    GSIDebugType_Count = 5
} GSIDebugType;

typedef enum GSIACResult {
    GSIACWaiting = 0,
    GSIACAvailable = 1,
    GSIACUnavailable = 2,
    GSIACTemporarilyUnavailable = 3
} GSIACResult;

typedef enum GSUdpErrorCode {
    GS_UDP_NO_ERROR = 0,
    GS_UDP_NO_MEMORY = 1,
    GS_UDP_REJECTED = 2,
    GS_UDP_NETWORK_ERROR = 3,
    GS_UDP_ADDRESS_ERROR = 4,
    GS_UDP_ALREADY_CONNECTED = 5,
    GS_UDP_TIMED_OUT = 6,
    GS_UDP_REMOTE_ERROR = 7,
    GS_UDP_SEND_FAILED = 8,
    GS_UDP_PARAMETER_ERROR = 10,
    GS_UDP_NOT_INITIALIZED = 11,
    GS_UDP_MSG_TOO_BIG = 12,
    GS_UDP_UNKNOWN_ERROR = 13
} GSUdpErrorCode;

typedef enum GSUdpCloseReason {
    GS_UDP_CLOSED_BY_LOCAL = 0,
    GS_UDP_CLOSED_BY_REMOTE = 1,
    GS_UDP_CLOSED_BY_COMM_ERROR = 2,
    GS_UDP_CLOSED_BY_LOW_MEM = 3
} GSUdpCloseReason;

typedef enum GSUdpPeerState {
    GS_UDP_PEER_CONNECTING = 0,
    GS_UDP_PEER_CONNECTED = 1,
    GS_UDP_PEER_CLOSING = 2,
    GS_UDP_PEER_CLOSED = 3
} GSUdpPeerState;

typedef u32 GSIDebugLevel;

typedef void (*GSIDebugCallback)(GSIDebugCategory cat, GSIDebugType type, GSIDebugLevel level, const char *format, va_list params);

struct GSIDebugInstance {
    /* 000 */ GSIDebugCallback debugCallback;  /* NULL: gsiDebugCallback (empty) is used; nothing in the ROM sets it */
    /* 004 */ s32 initialized;  /* mutex created */
    /* 008 */ OSMutex debugCrit;  /* 0x08 = data_02120e10, 0x18 bytes */
    /* 020 */ u8 debugLevel[GSIDebugCat_Count][GSIDebugType_Count];  /* 0x20 = data_02120e28; all 0, so no output */
};

struct GSIResolveHostnameInfo {
    /* 000 */ s32 unk_0;  /* never written on DS */
    /* 004 */ u32 ip;
};

typedef void (*gsUdpConnConnectedCallback)(u32 ip, u16 port, GSUdpErrorCode error, BOOL rejected, void *userData);

typedef void (*gsUdpConnClosedCallback)(u32 ip, u16 port, GSUdpCloseReason reason, void *userData);

typedef void (*gsUdpConnPingCallback)(u32 ip, u16 port, u32 latency, void *userData);

typedef void (*gsUdpConnReceivedDataCallback)(u32 ip, u16 port, const u8 *data, s32 len, BOOL reliable, void *userData);

typedef void (*gsUdpConnAttemptCallback)(u32 ip, u16 port, s32 latency, const u8 *data, s32 len, void *userData);

typedef void (*gsUdpErrorCallback)(GSUdpErrorCode code, void *userData);

typedef BOOL (*gsUdpUnknownMessageCallback)(u32 ip, u16 port, const u8 *data, s32 len, void *userData);

struct GSUdpEngineObject {
    /* 000 */ GT2Socket mSocket;
    /* 004 */ DArray mRemotePeers;  /* GSUdpRemotePeer */
    /* 008 */ DArray mMsgHandlers;  /* GSUdpMsgHandler, free callback gsUdpMsgHandlerFree */
    /* 00c */ BOOL mInitialized;
    /* 010 */ gsUdpConnConnectedCallback mAppConnected;
    /* 014 */ gsUdpConnClosedCallback mAppClosed;
    /* 018 */ gsUdpConnPingCallback mAppPingReply;
    /* 01c */ gsUdpConnReceivedDataCallback mAppReceivedData;
    /* 020 */ gsUdpConnAttemptCallback mAppConnAttempt;
    /* 024 */ gsUdpErrorCallback mAppNetworkError;
    /* 028 */ gsUdpUnknownMessageCallback mAppUnrecognized;
    /* 02c */ void *mAppUserData;
    /* 030 */ s32 mAppPendingConnections;  /* connects started without a handler */
    /* 034 */ u32 mLocalAddr;
    /* 038 */ u16 mLocalPort;
};

struct GSUdpMsgName {
    /* 000 */ char c [GS_UDP_MSG_HEADER_LEN];
};

struct GSUdpMsgHandler {
    /* 000 */ GSUdpMsgName mInitialMsg;  /* first 16 bytes of a connection request */
    /* 010 */ GSUdpMsgName mHeader;  /* first 16 bytes of every message; gp uses "gamespygp" for both */
    /* 020 */ DArray mPendingConnections;  /* array with 4 byte elements, see notes.md */
    /* 024 */ gsUdpConnClosedCallback mClosed;
    /* 028 */ gsUdpConnReceivedDataCallback mReceived;  /* gets the data without the header */
    /* 02c */ gsUdpConnConnectedCallback mConnected;
    /* 030 */ gsUdpConnPingCallback mPingReply;  /* only the first handler with a callback gets it */
    /* 034 */ gsUdpErrorCallback mNetworkError;
    /* 038 */ void *mUserData;  /* gp: its GPConnection */
};

struct GSUdpRemotePeer {
    /* 000 */ u32 mAddr;  /* network byte order */
    /* 004 */ u16 mPort;  /* host byte order */
    /* 006 */ u8 pad_6[0x2];
    /* 008 */ GT2Connection mConnection;
};

struct SOCKADDR {
    /* 000 */ u8 len;
    /* 001 */ u8 family;
    /* 002 */ u8 data[6];
};

struct SocPollFd {
    /* 000 */ SOCKET fd;
    /* 004 */ s16 events;
    /* 006 */ s16 revents;
};

typedef void (*ArrayMapFn)(void *elem, void *clientData);

typedef s32 (*ArrayMapFn2)(void *elem, void *clientData);

typedef ArrayMapFn TableMapFn;

typedef ArrayMapFn2 TableMapFn2;

#ifdef __cplusplus
extern "C" {
#endif

extern char data_0210f1c8[];
extern char data_0210f208[];
extern char data_0210f230[];
extern char data_0210f26c[];
extern char data_0210f29c[];
extern char data_0210f2c4[];
extern char data_0210f2fc[];
extern char data_0210f328[];
extern char data_0210f34c[];
extern char data_0210f374[];
extern char data_0210f390[];
extern char data_0210f3b4[];
extern char data_0210f3ec[];
extern char data_0210f418[];
extern char data_0210f45c[];
extern char data_0210f4a4[];
extern char data_0210f4dc[];
extern u8 data_0210f4fc[];
extern char data_0210f524[];
extern char data_0210f558[];
extern char data_0210f594[];
extern char data_0210f5c8[];
extern char data_0210f600[];
extern char data_0210f624[];
extern char data_0210f644[];
extern u8 sUdpEngine_gsUdpEngine[];

s32 gsUdpEngineGetEngine(void);
void gsUdpMsgHandlerFree(u8 *p0);
void gsUdpMsgHandlerCompare(s32 p0, s32 p1);
void gsUdpMsgHandlerCompare2(s32 p0, s32 p1);
s32 gsUdpRemotePeerCompare(u8 *p0, u8 *p1);
s32 gsUdpRemotePeerCompare2(u8 *p0, u8 *p1);
void gsUdpSocketError(void);
void gsUdpClosedRoutingCB(void *conn, s32 reason);
void gsUdpConnectedRoutingCB(void *addr, u32 reason);
void gsUdpPingRoutingCB(void *addr, void *data);
void gsUdpReceivedRoutingCB(void *conn, const u8 *data, s32 len, void *param);
BOOL gsUdpUnrecognizedMsgCB(void *unused, u32 ip, u16 port, void *a, void *b);
void gsUdpConnAttemptCB(void *unused, void *conn, u32 ip, u16 port, void *arg, const u8 *data, s32 len);
s32 gsUdpEngineIsInitialized(void);
s32 gsUdpEngineInitialize(u16 port, u32 a1, u32 a2, void *cb24, void *cb10, void *cb14, void *cb18, void *cb1c, void *cb28, void *cb20, void *param);
s32 gsUdpEngineGetPeerState(u32 ip, u16 port, s32 *out);
s32 gsUdpEngineStartTalkingToPeer(u32 ip, u16 port, const char *name, void *arg);
s32 gsUdpEngineSendMessage(u32 ip, u16 port, const char *name, const void *data, s32 len, s32 reliable);
s32 gsUdpEngineThink(void);
s32 gsUdpEngineShutdown(void);
s32 gsUdpEngineGetLocalPort(void);
s32 gsUdpEngineAddMsgHandler(const char *name, const char *name2, void *cb34, void *cb2c, void *cb24, void *cb30, void *cb28, void *param);
s32 gsUdpEngineRemoveMsgHandler(const char *name);
s32 gsUdpEngineNoMoreMsgHandlers(void);
BOOL gsUdpEngineNoApp(void);
s32 gsUdpEngineGetPeerOutBufferFreeSpace(u32 ip, u16 port);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_COMMON_GSUDPENGINE_H */
