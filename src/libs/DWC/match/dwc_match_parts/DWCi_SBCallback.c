#include <nitro/types.h>
#include "base.h"

typedef struct DWCFriendData DWCFriendData;
typedef struct DWCMatchControl DWCMatchControl;
typedef struct DWCNNInfo DWCNNInfo;
typedef struct DWCNode DWCNode;
typedef struct DWCSentCommand DWCSentCommand;
typedef struct GT2ConnectionCallbacks GT2ConnectionCallbacks;
typedef struct Glob_02097f80 Glob_02097f80;

struct DWCFriendData {
    /* 000 */ u32 word0;  /* bits 0..10 high part of the user id, bits 11..31 flags */
    /* 004 */ u32 word1;  /* type 1: low part of the user id; type 2: friend key low; type 3: profile id */
    /* 008 */ u32 word2;  /* type 1: player id; type 2: friend key high */
};

typedef void *GT2Connection;

struct GT2ConnectionCallbacks {
    /* 000 */ void (*connected)(GT2Connection conn, int result, u8 *message, int len);
    /* 004 */ void (*received)(GT2Connection conn, u8 *message, int len, BOOL reliable);
    /* 008 */ void (*closed)(GT2Connection conn, int reason);  /* 0 local, 1 remote, 2 / 3 communication or socket, 4 memory */
    /* 00c */ void (*ping)(GT2Connection conn, int latency);
};

struct DWCNode {
    /* 000 */ int profileId;  /* 0 = empty */
    /* 004 */ u32 publicIp;
    /* 008 */ u32 localIp;
    /* 00c */ u16 publicPort;  /* host order */
    /* 00e */ u16 localPort;
    /* 010 */ u32 connectIp;  /* address for GT2, result of the NAT negotiation */
    /* 014 */ u16 connectPort;
    /* 016 */ u8 aid;  /* ff = not given yet */
    /* 017 */ u8 hasPrivateAddr;  /* from SBServerHasPrivateAddress */
    /* 018 */ int repairFailures;  /* mesh repair stops above sMatchTuning.maxRepairFailures */
    /* 01c */ u64 nextRepairTick;  /* only 4-aligned, as in the copies */
    /* 024 */ u8 userData[4];  /* of the connect call, shown to the attempt callback */
};

struct DWCNNInfo {
    /* 000 */ u8 isServer;  /* 1: got the cookie from the client */
    /* 001 */ u8 retryCount;
    /* 002 */ u16 port;  /* of the partner's QR2 */
    /* 004 */ u32 ip;
    /* 008 */ u32 cookie;  /* 0 = finished; profile id low half | natCookie << 16 */
};

struct DWCSentCommand {
    /* 000 */ u8 command;  /* ff = none */
    /* 001 */ u8 retryCount;
    /* 002 */ u16 port;
    /* 004 */ u32 ip;
    /* 008 */ u32 data[0x20];
    /* 088 */ int profileId;
    /* 08c */ int wordCount;
    /* 090 */ u64 sendTick;
};

typedef void *GPConnection;

typedef void *GT2Socket;

typedef void (*DWCSuspendMatchCallback)(int result, BOOL suspend, void *param);

typedef void (*DWCMatchedSCCallback)(int error, BOOL cancel, BOOL self, BOOL isServer, int index, void *param);

typedef void (*DWCNewClientSCCallback)(int index, void *param);

typedef int (*DWCEvalPlayerCallback)(int index, void *param);

typedef BOOL (*DWCConnectAttemptCallback)(u8 *userData, void *param);

struct DWCMatchControl {
    /* 000 */ GPConnection *gpConnection;
    /* 004 */ GT2Socket *gt2Socket;
    /* 008 */ GT2ConnectionCallbacks *gt2Callbacks;
    /* 00c */ u8 gt2ConnectRetryCount;  /* up to 5 after a timeout */
    /* 00d */ u8 isEstablished;  /* a group was completed at least once */
    /* 00e */ u8 pad_e[2];
    /* 010 */ void *qr2;  /* qr2_t */
    /* 014 */ u8 role;
    /* 015 */ u8 matchType;  /* DWCMatchType, written through DWCMain by DWCi_SetMatchType */
    /* 016 */ u8 hostState;  /* DWCHostState */
    /* 017 */ u8 numEntry;  /* wanted players without the own one */
    /* 018 */ u8 isReserving;  /* a reservation is being processed */
    /* 019 */ u8 unk_19;  /* cleared only */
    /* 01a */ u8 pad_1a[2];
    /* 01c */ u32 suspendBitmap;  /* AIDs that asked for a suspend */
    /* 020 */ u64 suspendSendTick;
    /* 028 */ int isSuspended;  /* dwc_suspend */
    /* 02c */ u32 suspendRequest;  /* 0, 1, ff = none */
    /* 030 */ u8 suspendAnswered;
    /* 031 */ u8 pad_31[3];
    /* 034 */ DWCSuspendMatchCallback suspendCallback;
    /* 038 */ void *suspendParam;
    /* 03c */ u64 suspendStartTick;
    /* 044 */ u32 isSuspendRestartNeeded;  /* the request is set up again in DWCi_ProcessSuspendRequest */
    /* 048 */ u32 isSuspendRunning;
    /* 04c */ u8 isQR2ShutdownRequested;  /* done at the end of DWC_ProcessFriendsMatch */
    /* 04d */ u8 pad_4d[3];
    /* 050 */ int nodeCount;
    /* 054 */ DWCNode nodes[32];  /* [0] is the host; new nodes are put in front */
    /* 554 */ DWCNode peer;  /* node that is being connected */
    /* 57c */ DWCNode nextPeer;  /* client that the host has reserved, or the saved peer of a link */
    /* 5a4 */ u32 isMeshRepair;  /* peer is an existing node without GT2 connection */
    /* 5a8 */ u32 repairState;  /* match state when the repair was broken off, f = its gt2Connect still runs */
    /* 5ac */ DWCNode repairPeer;
    /* 5d4 */ u16 publicPort;  /* own QR2 port seen from outside */
    /* 5d6 */ u8 pad_5d6[2];
    /* 5d8 */ u32 publicIp;
    /* 5dc */ int reservingProfileId;
    /* 5e0 */ void *serverBrowser;
    /* 5e4 */ int searchRetry;  /* 1 / 2: repeat the search after 4 s / 12 s */
    /* 5e8 */ u64 searchRetryTick;
    /* 5f0 */ u64 searchLimitTick;  /* 30 s after each answer; error -85010 */
    /* 5f8 */ u8 nnRetryCount;
    /* 5f9 */ u8 nnFailureCount;  /* 5 failures: error -86420 */
    /* 5fa */ u16 natCookie;  /* random */
    /* 5fc */ u32 lastNNCookie;  /* received */
    /* 600 */ u64 nnFinishTick;  /* 10 s later the result handler runs again */
    /* 608 */ u64 gt2WaitTick;  /* 25 s limit for the connection of the host */
    /* 610 */ DWCNNInfo nnInfo;  /* 618 = cookie, not 0: negotiation can be cancelled */
    /* 61c */ int state;  /* DWCMatchState */
    /* 620 */ u8 sentNodeCount;  /* state 10 */
    /* 621 */ u8 friendIndexPos;  /* in friendIndexList */
    /* 622 */ u8 pad_622[2];
    /* 624 */ u32 unk_624;  /* set to 1 for a friends match, no reader found in seg40 and seg41 */
    /* 628 */ u8 unk_628;  /* cleared only */
    /* 629 */ u8 closingMode;  /* 1: closes on purpose, ignore the closed callbacks; 2: closing all in state 4 */
    /* 62a */ u8 isCancelling;
    /* 62b */ u8 reserveRetryCount;
    /* 62c */ u8 synRetryCount;
    /* 62d */ u8 cancelRetryCount;
    /* 62e */ u8 pollCount;  /* 5 unanswered polls: restart */
    /* 62f */ u8 isPollEnabled;
    /* 630 */ u16 maxLatency;  /* half of the longest connect time, ms, exchanged in syn-ack */
    /* 632 */ u16 cancelLatency;
    /* 634 */ u32 reserveCookie;  /* random, answer 2 must return it */
    /* 638 */ u32 isReserveDelayed;  /* own address unknown yet; again after 3 s */
    /* 63c */ u64 reserveDelayTick;
    /* 644 */ u32 reserveTimeout;  /* ms, 0 = off: 12000, 30000 or 3000 */
    /* 648 */ u64 reserveTick;
    /* 650 */ u32 synAckBitmap;
    /* 654 */ u32 cancelAckBitmap;
    /* 658 */ u64 synTick;
    /* 660 */ u64 cancelTick;
    /* 668 */ u64 closeWaitTick;
    /* 670 */ u64 pollTick;  /* state 8: limit in ms, 90000 or 12000 per node */
    /* 678 */ int profileId;  /* own */
    /* 67c */ int requestedProfileId;  /* host that got the reservation */
    /* 680 */ int newClientProfileId;  /* index given to the matched callback; 0 = self */
    /* 684 */ const char *gameName;
    /* 688 */ const char *secretKey;
    /* 68c */ struct DWCFriendData *friendList;
    /* 690 */ int friendCount;
    /* 694 */ u8 friendIndexList[0x40];
    /* 6d4 */ int friendIndexCount;
    /* 6d8 */ DWCSentCommand sentCommand;
    /* 770 */ DWCMatchedSCCallback matchedCallback;  /* DWCi_MatchedCallback of dwc_main */
    /* 774 */ void *matchedParam;
    /* 778 */ DWCNewClientSCCallback newClientCallback;
    /* 77c */ void *newClientParam;
    /* 780 */ DWCEvalPlayerCallback evalCallback;
    /* 784 */ void *evalParam;
    /* 788 */ u32 migrateAckBitmap;  /* nodes that accept the own host role */
    /* 78c */ u32 migrateTargetBitmap;  /* set by DWCi_ProcessConnectionClosed (DWCMain+adc): AIDs of the own and the still connected nodes when this node is first in the list */
    /* 790 */ int groupId;  /* own profile id + 100000000 + random below 10000000 */
    /* 794 */ u8 groupSearchRetryCount;  /* 15 */
    /* 795 */ u8 pad_795[3];
    /* 798 */ int isRejoining;  /* rejoin by group id; only cleared in this ROM, so the paths are dead */
    /* 79c */ u8 migrateRetryCount;
    /* 79d */ u8 migrateWaitCount;
    /* 79e */ u8 pad_79e[2];
    /* 7a0 */ u64 bitmapSendTick;  /* command 83 every 15 s */
    /* 7a8 */ u8 searchHostsNext;  /* toggle for hostSearchRate -1 and -2 */
    /* 7a9 */ u8 pad_7a9[3];
    /* 7ac */ int searchCount;  /* first searches repeat after 4 s, later ones after 12 s */
    /* 7b0 */ int topology;  /* DWCTopology */
    /* 7b4 */ u8 denyReason;  /* see DWC_MATCH_CMD_RESV_DENY */
    /* 7b5 */ u8 isMatchedCallbackMuted;  /* set by DWC_CloseAllConnectionsHard through DWCMain+b05 */
    /* 7b6 */ u8 maxReserveRetries;  /* 0, 1 or 5 */
    /* 7b7 */ u8 pad_7b7;
    /* 7b8 */ DWCConnectAttemptCallback attemptCallback;
    /* 7bc */ u8 userData[4];
    /* 7c0 */ void *attemptParam;
    /* 7c4 */ int isUnlocked;  /* 1 = LCK 0; cleared through DWCMain+b14 in 02091e90 when a connection closes and others remain or the match type is 2 or 3 */
    /* 7c8 */ u32 synId;  /* random number of the current group state, checked by command 83 */
    /* 7cc */ u64 suspendResendTime;  /* ms, 3000 or 8000 */
    /* 7d4 */ int isLockEnabled;  /* 1; 0 = LCK always 0 */
};

struct Glob_02097f80 {
    u8 pad0[0x14];
    s32 f14;
};

#pragma thumb on

extern Glob_02097f80 sMatchState_dwc_match;
extern char data_0210ec44[];
extern char data_0210ed44[];
extern char data_0210ed10[];

DWCMatchControl *DWCi_GetMatchCnt(void);
u64 OS_GetTick(void);
void DWCi_OnSBServerAdded(void *a);
s32 ServerBrowserCount(void *list);
void *ServerBrowserGetServer(void *list, s32 i);
BOOL DWCi_CheckServerKeys(void *srv);
void ServerBrowserRemoveServer(void *list, void *srv);
u32 SBServerGetPublicInetAddress(void *srv);
u16 SBServerGetPublicQueryPort(void *srv);
u32 SBServerGetPrivateInetAddress(void *srv);
u16 SBServerGetPrivateQueryPort(void *srv);
u8 SBServerHasPrivateAddress(void *srv);
s32 SBServerGetIntValue(void *srv, const char *key, s32 def);
void MI_CpuFill8(void *dst, u32 v, u32 size);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void DWCi_NodeInfoList_AddFront(DWCNode *info);
void DWCi_StartMatching(void);
u8 DWCi_NodeInfoList_GetFreeAid(void);
BOOL DWCi_EvaluateServers(s32 a);
void DWCi_RandomizeServers(void);
void DWCi_ClearNewNodeInfo(void);
void DWCi_StartReservation(u32 a);
void DWCi_CancelReservation(u32 a);
s32 DWCi_HandleMatchCommandError(void);
void DWCi_SetMatchStatus(s32 a);
void DWCi_SendResvCommandToFriend(s32 a, s32 b, u32 c);
void DWCi_StartNatNegotiation(s32 a, s32 b, void *c);
void DWCi_HandleNNError(void);
u32 DWCi_GetTopologyType(void);
void DWCi_ConnectToGameServerAsync(u32 a, s32 b, u32 c, u32 d, u32 e, u32 f, u32 g, void *h, u32 i);

void DWCi_SBCallback(void *list, s32 state, void *arg) {
    DWCNode info;
    DWCMatchControl *c;
    void *srv;
    s32 n;
    void *sel;
    s32 i;
    s32 best;
    s32 v;
    u32 a;
    s32 b;
    u64 t;

    sMatchState_dwc_match.f14++;
    if (DWCi_GetMatchCnt()->searchLimitTick != 0) {
        if ((u32)(state - 4) <= 1) {
            DWCi_GetMatchCnt()->searchLimitTick = 0;
        } else {
            t = OS_GetTick();
            DWCi_GetMatchCnt()->searchLimitTick = t + 0xefb5f7;
        }
    }
    switch (state) {
    case 0:
        DWCi_OnSBServerAdded(arg);
        break;
    case 4:
        DWCi_GetMatchCnt()->searchLimitTick = 0;
        for (i = 0; i < ServerBrowserCount(list); i++) {
            arg = ServerBrowserGetServer(list, i);
            if (!DWCi_CheckServerKeys(arg)) {
                ServerBrowserRemoveServer(list, arg);
                i--;
            }
        }
        switch (DWCi_GetMatchCnt()->state) {
        case 0x16:
            for (i = 0; i < ServerBrowserCount(list); i++) {
                arg = ServerBrowserGetServer(list, i);
                if (DWCi_GetMatchCnt()->publicIp != 0 && DWCi_GetMatchCnt()->publicIp == SBServerGetPublicInetAddress(arg) &&
                    DWCi_GetMatchCnt()->publicPort != 0 && DWCi_GetMatchCnt()->publicPort == SBServerGetPublicQueryPort(arg))
                    break;
            }
            if (i < ServerBrowserCount(list)) {
                MI_CpuFill8(&info, 0, sizeof(info));
                info.profileId = DWCi_GetMatchCnt()->profileId;
                info.aid = 0xff;
                info.publicIp = DWCi_GetMatchCnt()->publicIp;
                info.publicPort = DWCi_GetMatchCnt()->publicPort;
                info.localIp = SBServerGetPrivateInetAddress(arg);
                info.localPort = SBServerGetPrivateQueryPort(arg);
                info.hasPrivateAddr = SBServerHasPrivateAddress(arg);
                MI_CpuCopy8(DWCi_GetMatchCnt()->userData, info.userData, 4);
                if (DWCi_GetMatchCnt()->matchType == 0) {
                    DWCi_NodeInfoList_AddFront(&info);
                    DWCi_StartMatching();
                } else if (DWCi_GetMatchCnt()->matchType == 1) {
                    DWCi_NodeInfoList_AddFront(&info);
                    DWCi_StartMatching();
                } else if (DWCi_GetMatchCnt()->matchType == 2) {
                    info.aid = DWCi_NodeInfoList_GetFreeAid();
                    DWCi_NodeInfoList_AddFront(&info);
                    DWCi_StartMatching();
                } else if (DWCi_GetMatchCnt()->matchType == 3) {
                    DWCi_NodeInfoList_AddFront(&info);
                    DWCi_StartMatching();
                }
            } else {
                DWCi_GetMatchCnt()->searchRetry = 2;
                t = OS_GetTick();
                DWCi_GetMatchCnt()->searchRetryTick = t;
            }
            break;
        case 2:
            DWCi_EvaluateServers(1);
            DWCi_RandomizeServers();
            if (ServerBrowserCount(list) != 0) {
                srv = ServerBrowserGetServer(list, 0);
                DWCi_ClearNewNodeInfo();
                DWCi_GetMatchCnt()->peer.profileId = SBServerGetIntValue(srv, data_0210ec44, 0);
                DWCi_GetMatchCnt()->peer.aid = 0xff;
                DWCi_GetMatchCnt()->peer.publicIp = SBServerGetPublicInetAddress(srv);
                DWCi_GetMatchCnt()->peer.publicPort = SBServerGetPublicQueryPort(srv);
                DWCi_GetMatchCnt()->peer.localIp = SBServerGetPrivateInetAddress(srv);
                DWCi_GetMatchCnt()->peer.localPort = SBServerGetPrivateQueryPort(srv);
                DWCi_GetMatchCnt()->peer.hasPrivateAddr = SBServerHasPrivateAddress(srv);
                DWCi_StartReservation(DWCi_GetMatchCnt()->peer.profileId);
            } else {
                DWCi_GetMatchCnt()->searchRetry = 2;
                t = OS_GetTick();
                DWCi_GetMatchCnt()->searchRetryTick = t;
                DWCi_ClearNewNodeInfo();
            }
            break;
        case 4:
            while (ServerBrowserCount(list) != 0) {
                arg = ServerBrowserGetServer(list, 0);
                if (SBServerGetPublicInetAddress(arg) == DWCi_GetMatchCnt()->peer.publicIp &&
                    SBServerGetPublicQueryPort(arg) == DWCi_GetMatchCnt()->peer.publicPort)
                    break;
                ServerBrowserRemoveServer(list, arg);
            }
            if (ServerBrowserCount(list) != 0) {
                i = 0;
                v = SBServerGetIntValue(ServerBrowserGetServer(list, 0), data_0210ec44, 0);
                if (DWCi_GetMatchCnt()->matchType == 1) {
                    DWCi_GetMatchCnt();
                    if (v != DWCi_GetMatchCnt()->requestedProfileId || !DWCi_EvaluateServers(i)) {
                        DWCi_CancelReservation(DWCi_GetMatchCnt()->requestedProfileId);
                        if (DWCi_HandleMatchCommandError() == 0) {
                            DWCi_SetMatchStatus(3);
                            DWCi_ClearNewNodeInfo();
                            DWCi_SendResvCommandToFriend(0, 0, DWCi_GetMatchCnt()->requestedProfileId);
                            DWCi_HandleMatchCommandError();
                        }
                        break;
                    }
                }
                DWCi_SetMatchStatus(5);
                ServerBrowserGetServer(list, 0);
                DWCi_StartNatNegotiation(0, 0, &DWCi_GetMatchCnt()->peer.profileId);
                DWCi_HandleNNError();
            } else {
                DWCi_GetMatchCnt()->searchRetry = 2;
                t = OS_GetTick();
                DWCi_GetMatchCnt()->searchRetryTick = t;
            }
            break;
        case 0xc:
            n = ServerBrowserCount(list);
            if (n != 0) {
                if (n > 1) {
                    best = -1;
                    for (i = 0; i < n; i++) {
                        srv = ServerBrowserGetServer(list, i);
                        v = SBServerGetIntValue(srv, data_0210ed44, -1);
                        if (best < v) {
                            sel = srv;
                            best = v;
                        }
                    }
                } else {
                    sel = ServerBrowserGetServer(list, 0);
                }
                DWCi_ClearNewNodeInfo();
                i = 0;
                DWCi_GetMatchCnt()->peer.profileId = SBServerGetIntValue(sel, data_0210ec44, 0);
                DWCi_GetMatchCnt()->peer.aid = 0xff;
                DWCi_GetMatchCnt()->peer.publicIp = SBServerGetPublicInetAddress(sel);
                DWCi_GetMatchCnt()->peer.publicPort = SBServerGetPublicQueryPort(sel);
                DWCi_GetMatchCnt()->peer.localIp = SBServerGetPrivateInetAddress(sel);
                DWCi_GetMatchCnt()->peer.localPort = SBServerGetPrivateQueryPort(sel);
                DWCi_GetMatchCnt()->peer.hasPrivateAddr = SBServerHasPrivateAddress(sel);
                DWCi_GetMatchCnt()->matchType = SBServerGetIntValue(sel, data_0210ed10, i - 1);
                a = DWCi_GetTopologyType();
                b = SBServerGetIntValue(sel, data_0210ec44, 0);
                DWCi_ConnectToGameServerAsync(a, b, (u32)DWCi_GetMatchCnt()->matchedCallback, (u32)DWCi_GetMatchCnt()->matchedParam, (u32)DWCi_GetMatchCnt()->newClientCallback,
                              (u32)DWCi_GetMatchCnt()->newClientParam, (u32)DWCi_GetMatchCnt()->attemptCallback, DWCi_GetMatchCnt()->userData,
                              (u32)DWCi_GetMatchCnt()->attemptParam);
            } else {
                DWCi_GetMatchCnt()->searchRetry = 2;
                t = OS_GetTick();
                DWCi_GetMatchCnt()->searchRetryTick = t;
            }
            break;
        }
        break;
    case 5:
        break;
    }
    sMatchState_dwc_match.f14--;
}

#pragma thumb reset
