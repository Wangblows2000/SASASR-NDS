#ifndef GAME_NETWORK_NETSESSION_H
#define GAME_NETWORK_NETSESSION_H

#include <nitro/types.h>
#include "base.h"
#include "game/Network/FriendKeyExchange.h"
#include "game/Network/NetPacketQueue.h"
#include "game/Network/WfcLink.h"

typedef struct Cb_02041920 Cb_02041920;
typedef struct FriendKeyExchange FriendKeyExchange;
typedef struct Grp_02041920 Grp_02041920;
typedef struct NetCallback NetCallback;
typedef struct NetEventQueue NetEventQueue;
typedef struct NetHeap NetHeap;
typedef struct NetInfoRequests NetInfoRequests;
typedef struct NetPacketHeader NetPacketHeader;
typedef struct NetPacketPing NetPacketPing;
typedef struct NetPacketPong NetPacketPong;
typedef struct NetPacketQueue NetPacketQueue;
typedef struct NetPlayerSlot NetPlayerSlot;
typedef struct NetSampleStats NetSampleStats;
typedef struct NetSession NetSession;
typedef struct NetTimedMessage NetTimedMessage;
typedef struct UnkConn_02042434 UnkConn_02042434;
typedef struct UnkEnt_02042734 UnkEnt_02042734;
typedef struct UnkStruct_02042734 UnkStruct_02042734;
typedef struct UnkStruct_netgrp UnkStruct_netgrp;

#define NET_PLAYER_COUNT      4
#define NET_PLAYER_DATA_SIZE  0x40
#define NET_NAME_LENGTH       12          /* u16, with the ending 0 */
#define BOOT_TYPE             (*(vu16 *)DSSHARED(0x02fffc40))   /* 2 = started by DS Download Play */

typedef enum DWCErrorType {
    DWC_ETYPE_NO_ERROR = 0,
    DWC_ETYPE_LIGHT = 1,
    DWC_ETYPE_SHOW_ERROR = 2,
    DWC_ETYPE_SHUTDOWN_FM = 3,
    DWC_ETYPE_SHUTDOWN_GHTTP = 4,
    DWC_ETYPE_SHUTDOWN_ND = 5,
    DWC_ETYPE_DISCONNECT = 6,
    DWC_ETYPE_FATAL = 7
} DWCErrorType;

typedef enum NetSessionState {
    NET_STATE_LOADED = 201,
    NET_STATE_READY = 202,
    NET_STATE_START_TIME_SET = 203,
    NET_STATE_SKIP_INTRO = 204,
    NET_STATE_PAUSED = 205,
    NET_STATE_RESUME = 206,
    NET_STATE_RESULTS = 207
} NetSessionState;

typedef void (*NetPacketFunc)(void *object, NetPacketHeader *packet);

struct NetCallback {
    /* 000 */ void *object;
    /* 004 */ NetPacketFunc func;
};

struct NetPacketPing {
    /* 000 */ NetPacketHeader header;
    /* 004 */ u32 number;
    /* 008 */ u32 sendTime;
};

struct NetPacketPong {
    /* 000 */ NetPacketHeader header;
    /* 004 */ u32 number;
    /* 008 */ u32 sendTime;
    /* 00c */ u32 receiveTime;
};

struct NetPlayerSlot {
    /* 000 */ u8 data[3][0x40];  /* 0 and 1 double buffer to send or receive, 2 newest copy (own record is written here) */
    /* 0c0 */ u8 current;  /* valid buffer, 0 or 1 */
    /* 0c1 */ u8 isActive;
};

struct NetSampleStats {
    /* 000 */ s32 history[16];
    /* 040 */ s32 average;
    /* 044 */ s32 index;
    /* 048 */ s32 sum;
    /* 04c */ s32 count;  /* up to 16 */
};

struct NetSession {
    /* 000 */ NetHeap *heap;
    /* 004 */ NetEventQueue *events;
    /* 008 */ NetPlayerSlot *slots[4];
    /* 018 */ u8 initialData[0x40];  /* copied to the own data at Join; only cleared by the constructor */
    /* 058 */ u16 localName[12];
    /* 070 */ u16 names[4][12];
    /* 0d0 */ u32 playerMask;
    /* 0d4 */ u8 isJoined;
    /* 0d5 */ u8 localPlayer;  /* 0 = host on wireless links */
    /* 0d6 */ u8 pad_d6[2];
    /* 0d8 */ u32 wfcGroupId;  /* DWC_GetGroupID (DWC_GetGroupID), set by the WFC link */
    /* 0dc */ NetPacketQueue packets;
    /* 0f8 */ void *packetBuffer;  /* 2200 bytes */
    /* 0fc */ u32 dataTarget;  /* player that got the data last (WFC) */
    /* 100 */ u32 friendIds[4];  /* tentative, see notes */
    /* 110 */ NetCallback playerDataCallbacks[4];  /* NetController or front-end channel */
    /* 130 */ NetCallback messageCallback;
    /* 138 */ NetCallback stateCallback;
    /* 140 */ u32 pingTarget;
    /* 144 */ u32 pingDelay;  /* 30 calls */
    /* 148 */ u32 pingNumbers[4];  /* last number sent to each player */
    /* 158 */ NetSampleStats clockOffset[4];  /* remote minus local vblank count */
    /* 298 */ NetSampleStats roundTrip[4];  /* vblanks */
    /* 3d8 */ u32 states[4];
    /* 3e8 */ u32 localState;  /* NetSessionState */
    /* 3ec */ u8 isStateChanged;  /* send to all */
    /* 3ed */ u8 pad_3ed[3];
    /* 3f0 */ u32 stateSentMask;  /* players that have the state */
    /* 3f4 */ u8 areStatesEqual;  /* written only */
    /* 3f5 */ u8 pad_3f5[3];
    /* 3f8 */ NetInfoRequests *requests;
    /* 3fc */ u8 localFriendData[12];  /* DWCFriendData */
    /* 408 */ u32 startTime;  /* race start in vblanks */
    /* 40c */ u32 timedMessageTime;  /* tentative, never read */
    /* 410 */ u32 timedMessageValue;  /* tentative, never read */
    /* 414 */ u32 timedMessageSender;  /* tentative, never read */
    /* 418 */ u32 unk_418;  /* only cleared */
    /* 41c */ u32 unk_41c[4];  /* only cleared */
    /* 42c */ u32 unk_42c[4];  /* only cleared */
    /* 43c */ u32 dataDelay;  /* calls without player data */
    /* 440 */ FriendKeyExchange friendKeys;
    /* 46c */ u8 leader;  /* player number 0..3; written by ScriptNet_SetLeader (02050968), copied to the own lobby record by FrontEnd_ResetPlayers (0204ab0c) */
    /* 46d */ u8 pad_46d[3];
};

struct NetTimedMessage {
    /* 000 */ NetPacketHeader header;
    /* 004 */ u8 type;
    /* 005 */ u8 sender;
    /* 006 */ u8 value;
    /* 007 */ u8 time[4];
};

struct UnkStruct_netgrp {
    u8 pad0[4];
    u32 q;
    NetPlayerSlot *tab[4];
    u8 f18[0x40];
    u8 f58[0x18];
    u8 e70[4][0x18];
    u32 members;
    u8 active;
    u8 ch;
    u8 pad_d6[0x3d8 - 0xd6];
    u32 arr3d8[4];
    u32 f3e8;
    u8 f3ec;
    u8 pad_3ed[3];
    u32 f3f0;
    u8 pad_3f4[4];
    u32 f3f8;
};

typedef void (*Fn_02041920)(void *obj, NetPacketPong *msg);

struct Cb_02041920 {
    void *obj;
    Fn_02041920 fn;
};

struct Grp_02041920 {
    u8 pad0[4];
    u32 q;                      /* 0x004 */
    NetPlayerSlot *tab[4];       /* 0x008 */
    u8 f18[0x40];
    u8 f58[0x18];               /* 0x058 */
    u8 e70[4][0x18];            /* 0x070 */
    u32 members;                /* 0x0d0 */
    u8 active;                  /* 0x0d4 */
    u8 ch;                      /* 0x0d5 */
    u8 padd6[0xdc - 0xd6];
    u8 queue[0x110 - 0xdc];     /* 0x0dc */
    Cb_02041920 cbs[4];         /* 0x110 */
    Cb_02041920 cb130;          /* 0x130 */
    Cb_02041920 cb138;          /* 0x138 */
    u8 pad140[0x148 - 0x140];
    u32 seq[4];                 /* 0x148 */
    NetSampleStats st1[4];       /* 0x158 */
    NetSampleStats st2[4];       /* 0x298 */
    u32 arr3d8[4];              /* 0x3d8 */
    u8 pad3e8[0x3f8 - 0x3e8];
    u32 f3f8;                   /* 0x3f8 */
    u8 f3fc[0xc];               /* 0x3fc */
};

struct UnkEnt_02042734 {
    u32 key;
    u32 val;
};

struct UnkStruct_02042734 {
    u8 pad[0x110];
    UnkEnt_02042734 tab[4];
};

#ifdef __cplusplus
extern "C" {
#endif

NetSession *NetSession_ctor(NetSession *o, void *heap, u32 b);
void NetSession_SetLocalNameFromChars(u8 *o, const u8 *s);
void NetSession_SetLocalName(s32 p0, s32 p1);
s32 NetSession_GetLocalName(s32 p0);
s32 NetSession_GetPlayerName(s32 p0, s32 p1);
void NetSession_SetLocalFriendData(s32 p0, s32 p1);
void NetSession_Reset(u8 *o);
void NetSession_Update(u8 *o);
void NetSession_ProcessPackets(Grp_02041920 *o);
void NetSession_SendState(NetSession *p);
s32 NetSession_GetPlayerData(s32 p0, s32 p1);
s32 NetSession_IsJoined(s32 p0);
s32 NetSession_IsPlayerActive(s32 p0, s32 p1);
s32 NetSession_GetPlayerFriendId(s32 p0, s32 p1);
s32 NetSession_GetLocalPlayer(s32 p0);
s32 NetSession_GetPlayerMask(s32 p0);
u32 NetSession_GetRemotePlayerMask(u8 *p);
void NetSession_AddPlayer(u8 *o, u32 idx);
void NetSession_Join(UnkStruct_netgrp *p, u32 ch);
void NetSession_RemovePlayer(u8 *o, u32 idx);
void NetSession_Leave(u8 *o);
void NetSession_RemoveAllPlayers(NetSession *p);
void NetSession_ReceivePacket(u8 *o, const void *m);
void NetSession_SendUpdate(NetSession *o, UnkConn_02042434 *c);
void NetSession_DelaySend(s32 p0, s32 p1);
void NetSession_SetPlayerDataCallback(s32 p0, s32 p1, s32 p2, s32 p3);
void NetSession_ReplacePlayerDataCallback(UnkStruct_02042734 *o, u32 key, u32 nkey, u32 val);
void NetSession_SetMessageCallback(s32 p0, s32 p1, s32 p2);
void NetSession_SetStateCallback(s32 p0, s32 p1, s32 p2);
s32 NetSession_GetAverageRoundTrip(u8 *o);
s32 NetSession_GetMaxRoundTrip(u8 *o);
s32 NetSession_GetStartMargin(void);
void NetSession_SetStartTime(s32 p0, s32 p1);
s32 NetSession_GetStartTime(s32 p0);
void NetSession_ClearTimedMessage(s32 p0);
void NetSession_OnTimedMessage(u8 *o, u8 *m);
s32 NetSession_ToLocalTime(s32 p0, s32 p1, s32 p2);
s32 NetSession_SetState(s32 p0, s32 p1);
void NetSession_ChangeState(s32 p0, s32 p1);
s32 NetSession_GetState(s32 p0);
s32 NetSession_GetPlayerState(s32 p0, s32 p1);
BOOL NetSession_AreAllInState(u8 *o, u32 val);
void NetSession_UpdateStatesEqual(u8 *o);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_NETSESSION_H */
