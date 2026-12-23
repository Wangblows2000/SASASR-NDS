#ifndef GAME_NETWORK_WFCLINK_H
#define GAME_NETWORK_WFCLINK_H

#include <nitro/types.h>
#include "base.h"
#include "game/Network/NetLink.h"
#include "libs/DWC/base/dwc_connectinet.h"
#include "libs/NitroWiFi/ssl/ssl.h"

typedef struct CPSSslSession CPSSslSession;
typedef struct DWCApInfo DWCApInfo;
typedef struct DWCFriendData DWCFriendData;
typedef struct DWCInetControl DWCInetControl;
typedef struct DWCUserData DWCUserData;
typedef struct FriendKeyExchange FriendKeyExchange;
typedef struct NetLink NetLink;
typedef struct NetPacketHeader NetPacketHeader;
typedef struct NetPacketHeap NetPacketHeap;
typedef struct UnkMgr_02043be4 UnkMgr_02043be4;
typedef struct UnkMgr_02044524 UnkMgr_02044524;
typedef struct UnkMsg_02043be4 UnkMsg_02043be4;
typedef struct UnkStruct_02044088 UnkStruct_02044088;
typedef struct UnkStruct_02044328_WfcLink_GetFriendPlayerCount UnkStruct_02044328_WfcLink_GetFriendPlayerCount;
typedef struct UnkStruct_02044ccc UnkStruct_02044ccc;
typedef struct UnkStruct_02044dd8 UnkStruct_02044dd8;
typedef struct UnkStruct_020452e8 UnkStruct_020452e8;
typedef struct UnkStruct_wlobj UnkStruct_wlobj;
typedef struct UnkStruct_wlpeer UnkStruct_wlpeer;
typedef struct UnkThr_02043aec UnkThr_02043aec;
typedef struct WfcLink WfcLink;
typedef struct WfcLinkStatics WfcLinkStatics;
typedef struct WfcSendNode WfcSendNode;

struct NetPacketHeader {
    /* 000 */ u32 type : 8;  /* NetPacketType */
    /* 000 */ u32 sender : 4;  /* player; for 38 sent by the host: the player whose data it is */
    /* 000 */ u32 destination : 4;  /* player mask */
    /* 000 */ u32 size : 16;  /* with the header */
};

struct WfcLink {
    /* 000 */ NetLink base;
    /* 31a8 */ s32 matchMode;  /* WfcMatchMode */
    /* 31ac */ u8 isLoginDone;  /* set by OnLogin */
    /* 31ad */ u8 isUpdateDone;  /* set by OnServersUpdated */
    /* 31ae */ u8 unk_31ae;
    /* 31af */ u8 isUpdatingServers;
    /* 31b0 */ u8 unk_31b0;  /* 1 when idle or suspended, 0 when hosting, joining or resumed; no reader found */
    /* 31b1 */ u8 isFinished;
    /* 31b2 */ u8 isFriendsChanged;
    /* 31b3 */ u8 isLoggedIn;
    /* 31b4 */ u8 isFriendsMatchInited;
    /* 31b5 */ u8 isRankingInited;
    /* 31b6 */ u8 hasFailed;  /* read by script */
    /* 31b7 */ u8 isLoggingIn;
    /* 31b8 */ s32 errorCode;
    /* 31bc */ s32 errorType;  /* DWCErrorType */
    /* 31c0 */ s32 pendingErrorType;  /* consumed by HandleError */
    /* 31c4 */ DWCInetControl inetControl;  /* size 68 */
    /* 322c */ DWCApInfo apInfo;  /* size 40 */
    /* 326c */ u8 unk_326c[4];
    /* 3270 */ DWCUserData *userData;
    /* 3274 */ DWCFriendData *friends;
    /* 3278 */ s32 friendCount;  /* 40 */
    /* 327c */ u8 *friendRecords;  /* name per friend */
    /* 3280 */ s32 friendRecordSize;  /* 14 */
    /* 3284 */ u16 name[12];
    /* 329c */ u16 ownStatus;  /* WfcOwnStatus */
    /* 329e */ u16 friendStatus[0x40];
    /* 331e */ u8 pad_331e[0x2];
    /* 3320 */ void *recvBuffers[4];  /* 400 bytes each */
    /* 3330 */ u32 unk_3330;  /* (own id + 1) & 3; written only */
    /* 3334 */ u32 lastStateFrame;  /* player state is sent every 4 frames */
    /* 3338 */ s32 pingTarget;
    /* 333c */ s32 pingTimer;  /* 90 updates */
    /* 3340 */ u32 readyMask;  /* bit set at the first packet of a player */
    /* 3344 */ s32 hostFriendIndex;  /* friend whose game we joined, -1 = none */
    /* 3348 */ s32 latency[4];
    /* 3358 */ u8 isSendingDirect;  /* OnSent then leaves the lists alone */
    /* 3359 */ u8 hasTimedOut[4];
    /* 335d */ u8 pad_335d[0x3];
    /* 3360 */ WfcSendNode *sendQueue[4];
    /* 3370 */ FriendKeyExchange *friendKeys;  /* NetSession+440 (seg13); +28 is the FriendRosterAdapter pointer */
};

struct WfcLinkStatics {
    /* 000 */ s32 serverType;  /* value of match key "server_type", 0 */
    /* 004 */ WfcLink *link;  /* object for the DWC callbacks */
    /* 008 */ u32 intKey;  /* value of match key "int_key", frame counter */
};

struct WfcSendNode {
    /* 000 */ WfcSendNode *next[4];  /* one list per player id */
    /* 010 */ u16 pendingMask;
    /* 012 */ u16 sentMask;
    /* 014 */ NetPacketHeader packet;  /* followed by the data */
};

struct UnkStruct_02044ccc {
    u8 pad0[4];
    u8 *f4;
    u8 pad8[8];
    u32 state;
    u8 pad14[0x3330 - 0x14];
    u32 f3330;
};

struct UnkStruct_020452e8 {
    NetPacketHeap b;
    u8 pad[0x31b5 - sizeof(NetPacketHeap)];
    u8 unk31b5;
    u8 pad31b6[2];
    u32 unk31b8;
    u8 pad31bc[0x3270 - 0x31bc];
    u32 unk3270;
};

struct UnkStruct_02044dd8 {
    u8 pad0[4];
    u32 h;
    u8 pad8[0x3338 - 8];
    u32 idx;
    u32 timer;
};

struct UnkStruct_02044088 {
    u8 pad0[0xc];
    u32 fc;
    u8 pad10[0x31b8 - 0x10];
    u32 f31b8;
    volatile s32 f31bc;
    u32 f31c0;
};

struct UnkStruct_wlpeer {
    struct UnkStruct_wlpeer *next[4];
    u16 f10;
    u16 f12;
    u32 f14;
};

struct UnkStruct_wlobj {
    u32 vt;
    u32 h;               /* 0x4 */
    u32 f8;
    u32 fc;
    s32 f10;
    u8 pad14[0x3194 - 0x14];
    u8 sub[0x31a8 - 0x3194]; /* 0x3194: member object */
    u32 f31a8;
    u8 pad31ac[3];
    u8 f31af;
    u8 f31b0;
    u8 f31b1;
    u8 f31b2;
    u8 f31b3;
    u8 f31b4;
    u8 f31b5;
    u8 f31b6;
    u8 f31b7;
    u32 f31b8;
    u32 f31bc;
    u32 f31c0;
    u8 f31c4[0x322c - 0x31c4];
    struct {
        u32 type;
        u8 pad4[0x12];
        u8 f16;
        u8 pad17[0x40 - 0x17];
    } info;              /* 0x322c */
    u8 pad326c[4];
    u32 cfg[5];          /* 0x3270 */
    u8 f3284[0x18];
    u16 f329c;
    u16 f329e[0x40];
    u8 pad331e[2];
    u32 f3320[4];
    u32 f3330;
    u32 f3334;
    u32 f3338;
    u32 f333c;
    u32 f3340;
    s32 f3344;
    u32 f3348[4];
    u8 f3358;
    u8 f3359[4];
    u8 pad335d[3];
    struct UnkStruct_wlpeer *f3360[4];
    u32 f3370;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 sWfcMatchKeyStrings;
extern u32 WfcLink_vtable;
extern u8 data_021081c4;
extern u8 data_021081d0;
extern u8 data_021081dc;
extern u8 data_021081e4;
extern u8 data_021081ec;
extern u8 data_021081f4;
extern u8 data_02108224[];
extern WfcLinkStatics sWfcLinkState;
extern CPSSslSession session[4];

UnkStruct_wlobj *WfcLink_ctor(UnkStruct_wlobj *p, u32 a, u32 b, u32 c, u32 *cfg, u32 e);
s32 WfcLink_dtor(s32 p0);
s32 WfcLink_deletingDtor(s32 p0);
s32 WfcLink_GetLinkLevel(void);
s32 WfcLink_IsMatchSuspended(void);
s32 WfcLink_IsFinished(s32 p0);
void WfcLink_RequestLogin(s32 p0);
void WfcLink_RequestRankingInit(s32 p0);
void WfcLink_RequestRankingShutdown(s32 p0);
void WfcLink_Shutdown(s32 p0);
void WfcLink_RequestFriendMatch(s32 p0, s32 p1);
void WfcLink_RequestAnybodyMatch(s32 p0, s32 p1);
void WfcLink_RequestHostGame(s32 p0, s32 p1);
void WfcLink_RequestJoinFriend(s32 p0, s32 p1);
void WfcLink_RequestSuspendMatch(s32 p0);
void WfcLink_RequestResumeMatch(s32 p0);
void WfcLink_RequestUpdateServers(UnkThr_02043aec *o);
void WfcLink_RequestLeaveMatch(s32 p0);
void WfcLink_SendData(u8 *o, const void *src, u32 len, s32 max);
void WfcLink_SendPacket(s32 p0, u8 *p1, s32 p2, s32 p3);
void WfcLink_HandleMessage(UnkMgr_02043be4 *o, const UnkMsg_02043be4 *m);
void WfcLink_Update(WfcLink *p);
BOOL WfcLink_PollError(UnkStruct_02044088 *o);
void WfcLink_HandleError(WfcLink *p);
BOOL WfcLink_WaitNameCheck(u8 *o, s32 flag);
BOOL WfcLink_ConsumeUserDataDirty(WfcLink *o);
s32 WfcLink_ConsumeFriendsChanged(s32 p0);
s32 WfcLink_CanChangeFriendList(void);
s32 WfcLink_GetFriendStatus(s32 p0, s32 p1, u8 *p2);
u8 WfcLink_GetFriendPlayerCount(UnkStruct_02044328_WfcLink_GetFriendPlayerCount *o, u32 idx, u8 *out);
BOOL WfcLink_ConnectInternet(WfcLink *p);
void WfcLink_UpdateOwnStatus(WfcLink *p);
void WfcLink_Login(UnkMgr_02044524 *o);
void WfcLink_OnLogin(s32 p0);
void WfcLink_OnBuddyFriend(s32 p0);
void WfcLink_HandleShutdown(WfcLink *o);
void WfcLink_OnFriendMatchConnected(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
void WfcLink_OnNewClient(void);
s32 WfcLink_EvaluateFriendMatch(const char *s);
s32 WfcLink_OnConnectionAttempt(void);
void WfcLink_StartAnybodyMatch(WfcLink *p, u8 *arg);
void WfcLink_OnAnybodyMatchConnected(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
s32 WfcLink_EvaluateAnybodyMatch(const char *s);
void WfcLink_StartHosting(WfcLink *o, u8 *p);
void WfcLink_OnHostConnected(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
void WfcLink_OnJoinConnected(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
void WfcLink_OnServersUpdated(s32 p0, s32 p1);
void WfcLink_OnFriendStatus(s32 p0, s32 p1, s32 p2, s32 p3);
void WfcLink_OnFriendDeleted(u32 idx, u32 arg);
void WfcLink_OnSuspendMatch(void);
void WfcLink_HandleFriendStatus(WfcLink *p, u32 aid, u32 kind, const char *str);
void WfcLink_HandleFriendMatchConnected(UnkStruct_02044ccc *o, s32 ev, s32 a, s32 b, s32 c);
void WfcLink_HandleAnybodyMatchConnected(WfcLink *o, s32 ev, s32 a, s32 b, s32 c);
void WfcLink_PingNextPeer(UnkStruct_02044dd8 *o);
BOOL WfcLink_Transmit(WfcLink *p, const NetPacketHeader *m, s32 flag);
void WfcLink_CloseTimedOutPeers(WfcLink *o);
void WfcLink_HandleHostConnected(WfcLink *o, BOOL a, BOOL b, BOOL c);
void WfcLink_HandleJoinConnected(WfcLink *o, BOOL a, BOOL b, BOOL c, BOOL d);
void WfcLink_AddPeer(WfcLink *p, u32 aid);
void WfcLink_OnReceive(u32 n, u32 a, u32 b);
void WfcLink_OnSent(s32 p0, s32 p1);
void WfcLink_OnReceiveTimeout(s32 p0);
void WfcLink_OnConnectionClosed(s32 err, u32 a, u32 b, u16 aid);
void WfcLink_OnPing(s32 p0, s32 p1);
void WfcLink_InitRanking(UnkStruct_020452e8 *o);
s32 WfcLink_IsRankingReady(s32 p0);
void WfcLink_ForceError(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_WFCLINK_H */
