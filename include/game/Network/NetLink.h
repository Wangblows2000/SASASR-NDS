#ifndef GAME_NETWORK_NETLINK_H
#define GAME_NETWORK_NETLINK_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSystem/fnd/list.h"

typedef struct NNSFndLink NNSFndLink;
typedef struct NNSFndList NNSFndList;
typedef struct NNSiFndHeapHead NNSiFndHeapHead;
typedef struct NetEventQueue NetEventQueue;
typedef struct NetHeap NetHeap;
typedef struct NetLink NetLink;
typedef struct NetLinkMessage NetLinkMessage;
typedef struct NetLink_vtbl NetLink_vtbl;
typedef struct NetPacketHeader NetPacketHeader;
typedef struct NetPacketHeap NetPacketHeap;
typedef struct NetSession NetSession;
typedef struct OSMessageQueue OSMessageQueue;
typedef struct OSThread OSThread;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct UnkMsg_020434b0 UnkMsg_020434b0;
typedef struct UnkMsg_020434d8 UnkMsg_020434d8;
typedef struct UnkObj_020432e0 UnkObj_020432e0;
typedef struct UnkStruct_0204323c UnkStruct_0204323c;
typedef struct WfcMatchRequest WfcMatchRequest;
typedef struct WfcStatusData WfcStatusData;
typedef struct WfsShare WfsShare;

#define NET_GGID 0x008002d2

typedef enum NetLinkType {
    NET_LINK_NONE = 0,
    NET_LINK_HOST = 1,
    NET_LINK_CLIENT = 2,
    NET_LINK_WFC = 3
} NetLinkType;

typedef enum NetLinkState {
    NET_LINK_STATE_NONE = 0,
    NET_LINK_STATE_INIT_FAILED = 1,
    NET_LINK_STATE_SCANNING = 2,
    NET_LINK_STATE_CONNECTING = 3,
    NET_LINK_STATE_CONNECTED = 4,
    NET_LINK_STATE_HOST_RUNNING = 5,
    NET_LINK_STATE_MATCHING = 6,
    NET_LINK_STATE_MATCHED = 7,
    NET_LINK_STATE_DISCONNECTED = 8,
    NET_LINK_STATE_ERROR = 9,
    NET_LINK_STATE_HOST_READY = 10
} NetLinkState;

typedef enum WfcMessage {
    WFC_MSG_LOGIN = 0,
    WFC_MSG_SHUTDOWN = 1,
    WFC_MSG_RANKING_INIT = 2,
    WFC_MSG_RANKING_SHUTDOWN = 3,
    WFC_MSG_FRIEND_MATCH = 4,
    WFC_MSG_ANYBODY_MATCH = 5,
    WFC_MSG_HOST_GAME = 6,
    WFC_MSG_JOIN_FRIEND = 7,
    WFC_MSG_UPDATE_SERVERS = 8,
    WFC_MSG_SUSPEND_MATCH = 9,
    WFC_MSG_RESUME_MATCH = 10,
    WFC_MSG_LEAVE_MATCH = 11,
    WFC_MSG_SEND_DATA = 12,
    WFC_MSG_SEND_UNRELIABLE = 13,
    WFC_MSG_SEND_RELIABLE = 14
} WfcMessage;

typedef enum WfcMatchMode {
    WFC_MATCH_ANYBODY = 0,
    WFC_MATCH_FRIENDS = 3,
    WFC_MATCH_HOST = 4,
    WFC_MATCH_JOIN = 5
} WfcMatchMode;

typedef enum WfcOwnStatus {
    WFC_STATUS_IDLE = 0,
    WFC_STATUS_HOST_OPEN = 1,
    WFC_STATUS_HOST_SUSPENDED = 2,
    WFC_STATUS_UNSET = 65535
} WfcOwnStatus;

struct NNSiFndHeapHead {
    /* 000 */ u32 signature;  /* NNS_FND_*HEAP_SIGNATURE */
    /* 004 */ NNSFndLink link;  /* in sRootList or in the childList of the enclosing heap */
    /* 00c */ NNSFndList childList;  /* heaps created inside this one */
    /* 018 */ void *heapStart;
    /* 01c */ void *heapEnd;
    /* 020 */ u32 attribute;  /* bits 0..7: option flags (NNS_FND_HEAP_OPT_*) */
};

typedef NNSiFndHeapHead *NNSFndHeapHandle;

struct NetPacketHeap {
    /* 000 */ NetHeap *parent;
    /* 004 */ void *memory;
    /* 008 */ NNSFndHeapHandle heap;  /* blocks aligned to 20 (cache line) */
    /* 00c */ u32 allocCount;  /* total, never lowered */
    /* 010 */ u32 freeCount;
};

struct NetLink {
    /* 000 */ const struct NetLink_vtbl *vtable;
    /* 004 */ NetSession *session;
    /* 008 */ NetHeap *heap;
    /* 00c */ NetEventQueue *eventQueue;
    /* 010 */ s32 state;  /* NetLinkState */
    /* 014 */ u8 stack[0x3000];
    /* 3014 */ OSThread thread;  /* priority 15 */
    /* 30d4 */ OSMessageQueue messageQueue;
    /* 30f4 */ OSMessage messages[0x20];
    /* 3174 */ s32 type;  /* NetLinkType */
    /* 3178 */ OSThreadQueue wakeQueue;  /* the link thread sleeps here until the next frame */
    /* 3180 */ OSThreadQueue callbackQueue;  /* the link thread sleeps here until a WM callback */
    /* 3188 */ u8 isCallbackDone;
    /* 3189 */ u8 usesWakeQueue;  /* creator thread priority > 15 */
    /* 318a */ u8 isFreeRunning;  /* sleep 16 ms instead of waiting for the frame wake-up */
    /* 318b */ u8 pad_318b[0x1];
    /* 318c */ void (*mpStartCallback)(void *wmMessage);  /* only ever set to 0 */
    /* 3190 */ WfsShare *wfsShare;  /* from NetManager+20 (seg13): single-card file sharing */
    /* 3194 */ NetPacketHeap packetHeap;  /* built by the derived constructors */
};

struct NetLink_vtbl {
    void (*dtor)(NetLink *self);
    void (*deletingDtor)(NetLink *self);
    s32 (*GetLinkLevel)(NetLink *self);
    BOOL (*IsFinished)(NetLink *self);
    void (*Shutdown)(NetLink *self);
    BOOL (*SendData)(NetLink *self, const void *data, u32 size, s32 maxRetries);
    BOOL (*SendPacket)(NetLink *self, const NetPacketHeader *packet, BOOL reliable, s32 maxRetries);
    BOOL (*Transmit)(NetLink *self, NetPacketHeader *packet, BOOL reliable);
    void (*ForceError)(NetLink *self);
    void (*HandleMessage)(NetLink *self, NetLinkMessage *message);
    void (*Update)(NetLink *self);
};

struct NetLinkMessage {
    /* 000 */ u16 dataSize;  /* 0 without data */
    /* 002 */ u16 type;  /* one of the enums below, per link */
    /* 004 */ u8 data[1];  /* dataSize bytes */
};

struct WfcMatchRequest {
    /* 000 */ u8 maxPlayers;  /* 4 */
    /* 001 */ u8 unk_1;  /* callers pass 2 */
    /* 002 */ u8 unk_2;  /* callers pass b4 */
    /* 003 */ u8 friendCount;
    /* 004 */ u8 *friendList;  /* friend indices */
};

struct WfcStatusData {
    /* 000 */ u16 name[12];
    /* 018 */ u16 status;  /* WfcOwnStatus */
};

struct UnkMsg_020434d8 {
    u16 f0;
    u16 size;
};

struct UnkMsg_020434b0 {
    u16 f0;
    u16 size;
};

struct UnkStruct_0204323c {
    void *vtbl;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u8 stack[0x3000];
    u8 thread[0x30d4 - 0x3014];
    u8 mq[0x20];
    void *msgs[0x20];
    u32 a;
    u32 f3178;
    u32 f317c;
    u32 f3180;
    u32 f3184;
    u8 f3188;
    u8 f3189;
    u8 f318a;
    u8 pad318b;
    u32 f318c;
    u32 f3190;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 NetLink_vtable[];
extern s32 sNetMessageCount;

UnkStruct_0204323c *NetLink_ctor(UnkStruct_0204323c *o, u32 a, u32 b, u32 c, u32 d);
void NetLink_ThreadMain(UnkObj_020432e0 *o);
NetLink *NetLink_dtor(NetLink *o);
NetLink *NetLink_deletingDtor(NetLink *o);
NetLink *NetLink_dtorBase(NetLink *o);
void NetLink_CallMpStartCallback(s32 p0, s32 p1);
s32 NetLink_GetState(u8 *p0);
UnkMsg_020434b0 *NetLink_NewMessage(u8 *o, u16 size);
UnkMsg_020434d8 *NetLink_NewDataMessage(u8 *o, u16 size, u16 b);
s32 NetLink_GetType(s32 p0);
s32 NetLink_IsRunning(u8 *p0);
BOOL NetLink_PostMessage(NetLink *o, void *msg, s32 max);
void NetLink_WakeThread(s32 p0);
void NetLink_SetFreeRunning(s32 p0, s32 p1);
void NetLink_SignalCallbackDone(s32 p0);
void NetLink_WaitCallback(NetLink *o, BOOL wait);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_NETLINK_H */
