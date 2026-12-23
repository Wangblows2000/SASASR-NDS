#ifndef LIBS_DWC_MATCH_DWC_MATCH_H
#define LIBS_DWC_MATCH_DWC_MATCH_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/gp/types.h"
#include "libs/GameSpy/gt2/gt2Socket.h"
#include "libs/GameSpy/natneg/natneg.h"

typedef struct DWCConnectionInfo DWCConnectionInfo;
typedef struct DWCFriendData DWCFriendData;
typedef struct DWCMain DWCMain;
typedef struct DWCMainStatics DWCMainStatics;
typedef struct DWCMatchCommandHeader DWCMatchCommandHeader;
typedef struct DWCMatchCommandPacket DWCMatchCommandPacket;
typedef struct DWCMatchControl DWCMatchControl;
typedef struct DWCMatchKey DWCMatchKey;
typedef struct DWCMatchStatics DWCMatchStatics;
typedef struct DWCMatchSynNode DWCMatchSynNode;
typedef struct DWCMatchTuning DWCMatchTuning;
typedef struct DWCMatchWork DWCMatchWork;
typedef struct DWCNNInfo DWCNNInfo;
typedef struct DWCNode DWCNode;
typedef struct DWCNodeInfo DWCNodeInfo;
typedef struct DWCNodeInfoList DWCNodeInfoList;
typedef struct DWCRelayHeader DWCRelayHeader;
typedef struct DWCSentCommand DWCSentCommand;
typedef struct DWCSentMatchCommand DWCSentMatchCommand;
typedef struct DWCSyncNode DWCSyncNode;
typedef struct GPBuddyStatusView GPBuddyStatusView;
typedef struct GPRecvBuddyMessageArgView GPRecvBuddyMessageArgView;
typedef struct GT2ConnectionCallbacks GT2ConnectionCallbacks;
typedef struct Magic_020afbdc Magic_020afbdc;
typedef struct SOSockAddrInView SOSockAddrInView;
typedef struct Slot Slot;
typedef struct UnkAddr_02098b0c UnkAddr_02098b0c;
typedef struct UnkArg_02094058 UnkArg_02094058;
typedef struct UnkStruct93_021205fc UnkStruct93_021205fc;
typedef struct UnkStruct_02092e8c UnkStruct_02092e8c;
typedef struct W32Bytes4 W32Bytes4;
typedef struct W32Obj W32Obj;
typedef struct W32Peer W32Peer;
typedef struct W32Slot W32Slot;
typedef struct W33Ent W33Ent;

#define DWC_MAX_CONNECTIONS   32
#define DWC_MATCH_VERSION     90      /* 5a: dwc_mver, VER of the GP status, GPCM90vMAT, packet header */
#define DWC_MATCH_KEY_BASE    100     /* first id of a key added by the game */
#define DWC_MATCH_KEY_COUNT   0x9a    /* 154 */
#define DWC_MATCH_KEY_FIRST 100

typedef enum DWCState {
    DWC_STATE_INIT = 0,
    DWC_STATE_AVAILABLE_CHECK = 1,
    DWC_STATE_LOGIN = 2,
    DWC_STATE_ONLINE = 3,
    DWC_STATE_MATCHING = 4,
    DWC_STATE_CONNECTED = 5
} DWCState;

typedef enum DWCMatchType {
    DWC_MATCH_TYPE_ANYBODY = 0,
    DWC_MATCH_TYPE_FRIEND = 1,
    DWC_MATCH_TYPE_SC_SV = 2,
    DWC_MATCH_TYPE_SC_CL = 3
} DWCMatchType;

typedef enum DWCHostState {
    DWC_HOST_STATE_NONE = 0,
    DWC_HOST_STATE_CLIENT = 1,
    DWC_HOST_STATE_SERVER = 2
} DWCHostState;

typedef enum DWCTopology {
    DWC_TOPOLOGY_MESH = 0,
    DWC_TOPOLOGY_STAR = 1,
    DWC_TOPOLOGY_HYBRID = 2
} DWCTopology;

typedef enum DWCMatchState {
    DWC_MATCH_STATE_NONE = 0,
    DWC_MATCH_STATE_CL_WAIT = 1,
    DWC_MATCH_STATE_CL_SEARCH = 2,
    DWC_MATCH_STATE_CL_RESERVE = 3,
    DWC_MATCH_STATE_CL_SEARCH_HOST = 4,
    DWC_MATCH_STATE_CL_NN = 5,
    DWC_MATCH_STATE_CL_GT2 = 6,
    DWC_MATCH_STATE_CL_CANCEL_ACK = 7,
    DWC_MATCH_STATE_CL_SYN_ACK = 8,
    DWC_MATCH_STATE_MIGRATE_START = 9,
    DWC_MATCH_STATE_MIGRATE_SYNC = 10,
    DWC_MATCH_STATE_MIGRATE_END = 11,
    DWC_MATCH_STATE_SEARCH_GROUP = 12,
    DWC_MATCH_STATE_SV_WAIT = 13,
    DWC_MATCH_STATE_SV_NN = 14,
    DWC_MATCH_STATE_SV_GT2 = 15,
    DWC_MATCH_STATE_SV_SEND_LIST = 16,
    DWC_MATCH_STATE_SV_CANCEL_SYN = 17,
    DWC_MATCH_STATE_SV_CANCEL_WAIT = 18,
    DWC_MATCH_STATE_SV_SYN = 19,
    DWC_MATCH_STATE_SV_SYN_WAIT = 20,
    DWC_MATCH_STATE_CLOSE_WAIT = 21,
    DWC_MATCH_STATE_SEARCH_SELF = 22,
    DWC_MATCH_STATE_SV_SYN_RETRY = 23
} DWCMatchState;

typedef enum DWCMatchCommand {
    DWC_MATCH_CMD_RESERVATION = 1,
    DWC_MATCH_CMD_RESV_OK = 2,
    DWC_MATCH_CMD_RESV_DENY = 3,
    DWC_MATCH_CMD_RESV_WAIT = 4,
    DWC_MATCH_CMD_RESV_CANCEL = 5,
    DWC_MATCH_CMD_TELL_ADDR = 6,
    DWC_MATCH_CMD_NEW_CLIENT = 7,
    DWC_MATCH_CMD_LINK_CLIENT = 8,
    DWC_MATCH_CMD_LINK_DONE = 9,
    DWC_MATCH_CMD_CHANGE_CLIENT = 10,
    DWC_MATCH_CMD_CLOSE_LINK = 12,
    DWC_MATCH_CMD_CANCEL_SYN = 13,
    DWC_MATCH_CMD_CANCEL_SYN_ACK = 14,
    DWC_MATCH_CMD_CANCEL_ACK = 15,
    DWC_MATCH_CMD_KICK_LIST = 16,
    DWC_MATCH_CMD_POLL = 64,
    DWC_MATCH_CMD_POLL_ACK = 65,
    DWC_MATCH_CMD_MIGRATE_CHECK = 82,
    DWC_MATCH_CMD_MIGRATE_OK = 83,
    DWC_MATCH_CMD_MIGRATE_WAIT = 84,
    DWC_MATCH_CMD_MIGRATE_KNOWN = 85,
    DWC_MATCH_CMD_SEARCH_GROUP = 112,
    DWC_MATCH_CMD_SUSPEND = 130,
    DWC_MATCH_CMD_AID_BITMAP = 131
} DWCMatchCommand;

typedef enum DWCMatchStatus {
    DWC_MATCH_STATUS_INIT = 0,
    DWC_MATCH_STATUS_CL_WAITING = 1,
    DWC_MATCH_STATUS_CL_SEARCH_HOST = 2,
    DWC_MATCH_STATUS_CL_WAIT_RESV = 3,
    DWC_MATCH_STATUS_CL_SEARCH_EVAL_HOST = 4,
    DWC_MATCH_STATUS_CL_NN = 5,
    DWC_MATCH_STATUS_CL_GT2 = 6,
    DWC_MATCH_STATUS_CL_CANCEL_SYN = 7,
    DWC_MATCH_STATUS_CL_SYN = 8,
    DWC_MATCH_STATUS_CL_SVDOWN_START = 9,
    DWC_MATCH_STATUS_CL_SVDOWN_POLL = 10,
    DWC_MATCH_STATUS_CL_SVDOWN_END = 11,
    DWC_MATCH_STATUS_CL_SEARCH_GROUP_HOST = 12,
    DWC_MATCH_STATUS_SV_WAITING = 13,
    DWC_MATCH_STATUS_SV_OWN_NN = 14,
    DWC_MATCH_STATUS_SV_OWN_GT2 = 15,
    DWC_MATCH_STATUS_SV_WAIT_CL_LINK = 16,
    DWC_MATCH_STATUS_SV_CANCEL_SYN = 17,
    DWC_MATCH_STATUS_SV_CANCEL_SYN_WAIT = 18,
    DWC_MATCH_STATUS_SV_SYN = 19,
    DWC_MATCH_STATUS_SV_SYN_WAIT = 20,
    DWC_MATCH_STATUS_WAIT_CLOSE = 21,
    DWC_MATCH_STATUS_SEARCH_OWN = 22,
    DWC_MATCH_STATUS_SV_SYN_DROPPED = 23
} DWCMatchStatus;

typedef enum DWCMatchRole {
    DWC_MATCH_ROLE_NONE = 0,
    DWC_MATCH_ROLE_SERVER = 2,
    DWC_MATCH_ROLE_CLIENT = 3
} DWCMatchRole;

typedef enum DWCTopologyType {
    DWC_TOPOLOGY_TYPE_HYBRID = 0,
    DWC_TOPOLOGY_TYPE_STAR = 1,
    DWC_TOPOLOGY_TYPE_FULLMESH = 2
} DWCTopologyType;

typedef enum DWCResvDenyReason {
    DWC_RESV_DENY_FULL = 16,
    DWC_RESV_DENY_CLOSED = 17,
    DWC_RESV_DENY_CONDITION = 18,
    DWC_RESV_DENY_LOCKED = 19,
    DWC_RESV_DENY_TO_CLIENT = 20,
    DWC_RESV_DENY_NOT_FRIEND = 21,
    DWC_RESV_DENY_ATTEMPT_CALLBACK = 22,
    DWC_RESV_DENY_OTHER_HOST = 23,
    DWC_RESV_DENY_ILLEGAL_MESH = 24
} DWCResvDenyReason;

typedef enum DWCConnectStep {
    DWC_CONNECT_STEP_HOST = 0,
    DWC_CONNECT_STEP_CLIENT = 1,
    DWC_CONNECT_STEP_ACCEPTED = 2,
    DWC_CONNECT_STEP_SYNCED = 3
} DWCConnectStep;

typedef enum DWCCancelLevel {
    DWC_CANCEL_FINISH = 0,
    DWC_CANCEL_RESTART = 1,
    DWC_CANCEL_KEEP = 2
} DWCCancelLevel;

typedef enum DWCQR2Key {
    DWC_QR2_KEY_NUMPLAYERS = 8,
    DWC_QR2_KEY_MAXPLAYERS = 10,
    DWC_QR2_KEY_PID = 50,
    DWC_QR2_KEY_MTYPE = 51,
    DWC_QR2_KEY_MVER = 52,
    DWC_QR2_KEY_EVAL = 53,
    DWC_QR2_KEY_GROUPID = 54,
    DWC_QR2_KEY_HOSTSTATE = 55,
    DWC_QR2_KEY_SUSPEND = 56
} DWCQR2Key;

typedef enum DWCTransType {
    DWC_TRANS_TYPE_USER = 1,
    DWC_TRANS_TYPE_MATCH_SYN = 2,
    DWC_TRANS_TYPE_MATCH_SYN_ACK = 3,
    DWC_TRANS_TYPE_MATCH_ACK = 4
} DWCTransType;

typedef enum DWCTransRecvState {
    DWC_TRANS_RECV_NOBUF = 0,
    DWC_TRANS_RECV_HEADER = 1,
    DWC_TRANS_RECV_BODY = 2,
    DWC_TRANS_RECV_SYSTEM = 3,
    DWC_TRANS_RECV_ERROR = 4
} DWCTransRecvState;

struct DWCConnectionInfo {
    /* 000 */ u8 index;  /* in sConnections_dwc_main */
    /* 001 */ u8 aid;
    /* 002 */ u8 pad_2[2];
    /* 004 */ int profileId;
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

struct DWCNodeInfo {
    /* 000 */ s32 profileId;  /* 0 = empty */
    /* 004 */ u32 publicIp;
    /* 008 */ u32 localIp;
    /* 00c */ u16 publicPort;
    /* 00e */ u16 localPort;
    /* 010 */ u32 gt2Ip;  /* address that GT2 connects to */
    /* 014 */ u16 gt2Port;  /* host byte order */
    /* 016 */ u8 aid;  /* ff = not known */
    /* 017 */ u8 hasPrivateAddress;
    /* 018 */ s32 meshFailCount;  /* no more tries above 5 (0210ebe0) */
    /* 01c */ u64 nextMeshTryTick;
    /* 024 */ u8 attemptUserData[4];  /* also copied as one u32 */
};

struct DWCNodeInfoList {
    /* 000 */ s32 count;
    /* 004 */ DWCNodeInfo nodes[32];  /* node 0 is the host */
};

struct DWCSentMatchCommand {
    /* 000 */ u8 command;  /* ff = none */
    /* 001 */ u8 resendCount;
    /* 002 */ u16 port;
    /* 004 */ u32 ip;
    /* 008 */ u32 data[32];
    /* 088 */ u32 profileId;
    /* 08c */ s32 count;  /* words in data */
    /* 090 */ u64 tick;  /* also used as time of an accepted reservation */
};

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

struct DWCMainStatics {
    /* 000 */ int lastSocketError;  /* of the GT2 socket */
    /* 004 */ DWCMain *work;
};

struct DWCMatchCommandHeader {
    /* 000 */ u8 magic[4];  /* bb 49 cc 4d */
    /* 004 */ u32 version;  /* 90 */
    /* 008 */ u8 command;
    /* 009 */ u8 dataSize;  /* bytes */
    /* 00a */ u16 port;
    /* 00c */ u32 ip;
    /* 010 */ int profileId;
};

struct DWCMatchCommandPacket {
    /* 000 */ u8 magic[4];  /* bb 49 cc 4d (written with a 5 byte copy, the 0 falls into version) */
    /* 004 */ u32 version;  /* 5a = 90, also dwc_mver and VER */
    /* 008 */ u8 command;  /* DWCMatchCommand */
    /* 009 */ u8 size;  /* bytes of data, count * 4 */
    /* 00a */ u16 publicPort;  /* sender */
    /* 00c */ u32 publicIp;  /* sender */
    /* 010 */ u32 profileId;  /* sender */
    /* 014 */ u32 data[32];
};

struct DWCMatchKey {
    /* 000 */ u8 keyId;  /* 100.., 0 = free */
    /* 001 */ u8 isString;
    /* 002 */ u16 unk_2;  /* always 0 */
    /* 004 */ char *name;  /* copy, heap 4 */
    /* 008 */ const void *value;  /* int * or char *, read when the key is sent */
};

struct DWCMatchStatics {
    /* 000 */ int isInNNThink;  /* then DWCi_FreeNatNegotiation only sets the flag at 8 */
    /* 004 */ struct DWCMatchControl *control;
    /* 008 */ int isNNFreeRequested;
    /* 00c */ char *addFilter;  /* copy of the filter argument, heap 4 */
    /* 010 */ int isSBFreeRequested;
    /* 014 */ int sbCallbackDepth;  /* not 0 while the server browser callback may run */
    /* 018 */ u64 stateChangeTick;
};

struct DWCMatchSynNode {
    /* 000 */ u32 aidAndPrivate;  /* aid | hasPrivateAddress << 16 */
    /* 004 */ u32 profileId;
    /* 008 */ u32 publicIp;
    /* 00c */ u32 localIp;
    /* 010 */ u32 ports;  /* publicPort << 16 | localPort */
    /* 014 */ u8 attemptUserData[4];
};

struct DWCMatchTuning {
    /* 000 */ int hostSearchRate;  /* 2 hosts first, then hosts and single players; -1 in turn; else percent */
    /* 004 */ int maxRepairFailures;
};

struct DWCMatchWork {
    /* 000 */ u32 isInNNThink;
    /* 004 */ DWCMatchControl *control;
    /* 008 */ u32 isNNFreePending;
    /* 00c */ char *addFilter;  /* user filter for DWC_ConnectToAnybodyAsync */
    /* 010 */ u32 isSBFreePending;
    /* 014 */ s32 sbCallbackDepth;
    /* 018 */ u64 statusChangeTick;
};

struct DWCRelayHeader {
    /* 000 */ u8 mark[3];  /* 46 fc 57 */
    /* 003 */ u8 aid;  /* original sender */
    /* 004 */ u32 aidBitmap;  /* receivers */
};

struct DWCSyncNode {
    /* 000 */ u32 aidAndPrivate;  /* aid | hasPrivateAddr << 16 */
    /* 004 */ int profileId;
    /* 008 */ u32 publicIp;
    /* 00c */ u32 localIp;
    /* 010 */ u32 ports;  /* localPort | publicPort << 16 */
    /* 014 */ u8 userData[4];
};

struct GPBuddyStatusView {
    /* 000 */ u32 profileId;
    /* 004 */ u32 status;  /* 4 = friend is host of an anybody or friends match, 6 = hosts a game */
    /* 008 */ char statusString [0x100];  /* match part: "/SCM/n/SCN/n/VER/90/LCK/n" */
    /* 108 */ char locationString [0x100];  /* own status data of the game */
    /* 208 */ u8 unk_208[0xc];  /* not read here (official struct: address and port of the friend) */
};

struct GPRecvBuddyMessageArgView {
    /* 000 */ u32 profileId;
    /* 004 */ u32 date;  /* GP error callback: +4 is the error code */
    /* 008 */ char *message;
};

struct SOSockAddrInView {
    /* 000 */ u8 len;
    /* 001 */ u8 family;  /* 2 */
    /* 002 */ u16 port;  /* network order */
    /* 004 */ u32 addr;
};

typedef void (*DWCMatchedCallback)(s32 error, s32 isCancelled, s32 isSelf, s32 isServer, s32 friendIndex, u32 param);

typedef void (*DWCNewClientCallback)(s32 friendIndex, u32 param);

typedef void (*DWCSuspendCallback)(s32 result, BOOL suspend, u32 param);

struct Slot {
    u8 id;
    u8 flag;
    u16 unk2;
    char *name;
    u32 unk8;
};

typedef void (*W32ConnCb)(s32, s32, s32, s32, s32, u32);

struct W32Bytes4 {
    u8 b[4];
};

struct W33Ent {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 unk16;
    u8 unk17;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 unk24;
};

struct W32Peer {
    u32 unk0;
    u32 unk4;           /* 0x04 */
    u8 pad8[4];
    u16 unkC;           /* 0x0c */
    u8 padE[8];
    u8 unk16;           /* 0x16 */
    u8 pad17[1];
};

struct W32Slot {
    u8 unk0;
    u8 pad1[3];
    u32 unk4;
    u32 unk8;
};

struct UnkStruct93_021205fc {
    u32 unk0;
    void *obj;
    u32 unk8;
    char *str;          /* 0x0c */
};

/* object returned by DWCi_GetMatchCnt */
struct W32Obj {
    u8 pad0[4];
    u32 *unk4;          /* 0x04 */
    u8 pad8[5];
    u8 unkD;            /* 0x0d */
    u8 padE[2];
    void *unk10;        /* 0x10 */
    u8 unk14;           /* 0x14 */
    u8 unk15;           /* 0x15 */
    u8 unk16;           /* 0x16 */
    u8 unk17;           /* 0x17 */
    u8 unk18;           /* 0x18 */
    u8 pad19[3];
    u32 unk1C;          /* 0x1c */
    u32 unk20;          /* 0x20 */
    u32 unk24;          /* 0x24 */
    s32 unk28;          /* 0x28 */
    u32 unk2C;          /* 0x2c */
    u8 unk30;           /* 0x30 */
    u8 pad31[3];
    u32 unk34;          /* 0x34 */
    u32 unk38;          /* 0x38 */
    u32 unk3C[2];       /* 0x3c (u64) */
    u32 unk44;          /* 0x44 */
    u32 unk48;          /* 0x48 */
    u8 unk4C;           /* 0x4c */
    u8 pad4D[0x554 - 0x4d];
    u32 unk554;         /* 0x554 */
    u32 unk558;         /* 0x558 */
    u8 pad55C[4];
    u16 unk560;         /* 0x560 */
    u8 pad562[0x56a - 0x562];
    u8 unk56A;          /* 0x56a */
    u8 pad56B[0x57c - 0x56b];
    W32Peer unk57C;     /* 0x57c */
    u8 pad594[0x5d4 - 0x594];
    u16 unk5D4;         /* 0x5d4 */
    u8 pad5D6[2];
    u32 unk5D8;         /* 0x5d8 */
    u32 unk5DC;         /* 0x5dc */
    void *unk5E0;       /* 0x5e0 */
    u8 pad5E4[0x5f8 - 0x5e4];
    u8 unk5F8;          /* 0x5f8 */
    u8 unk5F9;          /* 0x5f9 */
    u8 pad5FA[2];
    u32 unk5FC;         /* 0x5fc */
    u32 unk600;         /* 0x600 */
    u32 unk604;         /* 0x604 */
    u8 pad608[0x61c - 0x608];
    s32 unk61C;         /* 0x61c */
    u8 pad620[0x629 - 0x620];
    u8 unk629;          /* 0x629 */
    u8 unk62A;          /* 0x62a */
    u8 pad62B[3];
    u8 unk62E;          /* 0x62e */
    u8 pad62F[0x634 - 0x62f];
    u32 unk634;         /* 0x634 */
    u8 pad638[0x650 - 0x638];
    u32 unk650;         /* 0x650 */
    u8 pad654[4];
    u64 unk658;         /* 0x658 */
    u64 unk660;         /* 0x660 */
    u8 pad668[8];
    u64 unk670;         /* 0x670 */
    u32 unk678;         /* 0x678 */
    u32 unk67C;         /* 0x67c */
    void *unk680;       /* 0x680 */
    u32 unk684;         /* 0x684 */
    u32 unk688;         /* 0x688 */
    u32 unk68C;         /* 0x68c */
    u8 pad690[4];
    u8 unk694[0x40];    /* 0x694 */
    s32 unk6D4;         /* 0x6d4 */
    u8 unk6D8;          /* 0x6d8 */
    u8 pad6D9[0x770 - 0x6d9];
    W32ConnCb cb;       /* 0x770 */
    u32 cbArg;          /* 0x774 */
    u8 pad778[0x788 - 0x778];
    u32 unk788;         /* 0x788 */
    u8 pad78C[4];
    u32 unk790;         /* 0x790 */
    u8 pad794[4];
    u32 unk798;         /* 0x798 */
    u8 pad79C[0x7a8 - 0x79c];
    u8 unk7A8;          /* 0x7a8 */
    u8 pad7A9[3];
    u32 unk7AC;         /* 0x7ac */
    u8 pad7B0[0x7b8 - 0x7b0];
    u32 unk7B8;         /* 0x7b8 */
    W32Bytes4 unk7BC;   /* 0x7bc */
    u32 unk7C0;         /* 0x7c0 */
    u32 unk7C4;         /* 0x7c4 */
    u8 pad7C8[4];
    u32 unk7CC;         /* 0x7cc */
    u32 unk7D0;         /* 0x7d0 */
};

struct UnkAddr_02098b0c {
    u8 pad0[2];
    u16 unk2;
    u32 unk4;
};

struct UnkArg_02094058 {
    s32 n;
    u32 e[1][6];
};

struct UnkStruct_02092e8c {
    u8 pad[0xb4];
    s32 unkB4;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 kServerWeights_dwc_match[];
extern s32 sMatchTuning_dwc_match;
extern char data_0210ebe4[];
extern char data_0210ebec[];
extern char data_0210ebf8[];
extern char data_0210ec04[];
extern u8 data_0210ec1c[];
extern char data_0210ec20[];
extern char data_0210ec24[];
extern char data_0210ec28[];
extern u8 data_0210ec2c[];
extern char data_0210ec30[];
extern char data_0210ec3c[];
extern u8 data_0210ec44[];
extern char data_0210ec4c[];
extern u8 data_0210ec74[];
extern u8 data_0210ec80[];
extern char data_0210ec90[];
extern char data_0210eca8[];
extern u8 data_0210ed04[];
extern u8 data_0210ed10[];
extern u8 data_0210ed1c[];
extern u8 data_0210ed28[];
extern char data_0210ed30[];
extern char data_0210ed38[];
extern char data_0210ed40[];
extern char data_0210ed44[];
extern char data_0210ed50[];
extern u8 data_0210ed5c[];
extern char data_0210ed68[];
extern char data_0210ed88[];
extern char data_0210eda8[];
extern char data_0210edcc[];
extern char data_0210edec[];
extern char data_0210ee20[];
extern char data_0210ee64[];
extern char data_0210ee90[];
extern char data_0210eec4[];
extern char data_0210eee0[];
extern Magic_020afbdc NNMagicData;
extern UnkStruct93_021205fc sMatchState_dwc_match;
extern W32Slot sGameMatchKeys_dwc_match[154];

void DWCi_FreeNatNegotiation(void);
s32 DWCi_CancelMatching(void);
BOOL DWCi_CanCancelMatching(void);
u32 DWC_AddMatchKeyInt(u32 id, const char *name, u32 a2);
u32 DWC_AddMatchKeyString(u32 id, const char *name, u32 a2);
s32 DWC_GetMatchIntValue(s32 a, s32 b, s32 c);
s32 DWC_GetMatchState(void);
s32 DWC_GetGroupID(void);
void DWC_RequestSuspendMatchAsync(void);
s32 DWC_GetSuspendMatch(void);
void DWCi_MatchInit(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3);
s32 DWCi_QR2Startup(void);
void DWCi_ConnectToAnybodyAsync(u32 a0, u32 a1, const char *str, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11);
void DWCi_ConnectToFriendsAsync(u32 a0, void *a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4, u32 s5, u32 s6, u32 s7, u32 s8);
void DWCi_SetupGameServer(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4);
void DWCi_ConnectToGameServerAsync(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4);
void DWCi_ProcessQR2(UnkStruct_02092e8c *p);
void DWCi_MatchProcess(s32 arg);
BOOL DWCi_GT2UnrecognizedMessageCallback(s32 unused, u32 ip, s32 port, u8 *name, s32 e);
void DWCi_GT2ConnectAttemptCallback(u32 a0, u32 sock, u32 ip, u16 port, s32 a4, const char *s5, u32 a6);
void DWCi_GetGT2ConnectMessage(s32 p0, s32 p1);
void DWCi_GT2ConnectedCallback(u32 a0, s32 a1);
void DWCi_ProcessGPMatchCommand(s32 unused, s32 b, u8 *str);
void DWCi_ClearSentCommand(void);
void DWCi_StopMatchingWithError(s32 a, s32 b);
void DWCi_ClearHostedGroup(void);
void DWCi_ProcessMatchSyncPacket(s32 p0, s32 p1, s32 p2);
void DWCi_ProcessMatchSyncPacketMesh(u32 a0, s32 a1, UnkArg_02094058 *a2);
void DWCi_ProcessMatchSyncPacketHybrid(void);
void DWCi_CloseConnectionsNotInBitmap(u32 mask);
void DWCi_ProcessAidBitmapCommand(u8 *p0);
BOOL DWCi_ProcessClosedInMatching(s32 a0, s32 a1);
void DWCi_RestartAfterClientClosed(s32 p0);
void DWCi_SetMatchGPStatus(u32 a0);
void DWCi_MatchShutdown(void);
s32 DWCi_IsMatchShutdown(void);
void DWCi_InitMatchParam(s32 a0);
void DWCi_InitMatching(u8 a, u8 b, W32ConnCb cb, u32 arg);
void DWCi_CloseMatching(void);
s32 DWCi_UpdateServerBrowserAsync(u32 a0);
s32 DWCi_GetDefaultMatchFilter(char *buf, const char *a, const char *b, const char *c, u8 type);
BOOL DWCi_IsPrivateIp(u32 ip);
s32 DWCi_StartNatNegotiation(s32 a0, u32 a1, DWCNode *a2);
s32 DWCi_DoNatNegotiationAsync(DWCNNInfo *p);
s32 DWCi_IsGt2Reachable(s32 p0, s32 p1);
s32 DWCi_SendMatchCommand(s32 a0, u32 a1, u32 a2, u16 a3, void *s0, u32 s1);
void DWCi_MakeMatchCommandPacket(DWCMatchCommandPacket *dst, u8 type, const void *src, s32 n);
void DWCi_SendSBMsgCommand(u8 type, u32 a, u32 b, const void *src, s32 n);
void DWCi_SendGPBuddyMsgCommand(s32 a, u8 type, u32 c, const char *str);
BOOL DWCi_ProcessRecvMatchCommand(u8 cmd, u32 src, u32 a2, u16 a3, const u32 *data, s32 len);
s32 DWCi_CheckResvCommand(s32 a0, u32 a1, u16 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3);
s32 DWCi_CheckResvCommandFromNewClient(u32 a0, u32 a1, u32 a2, s32 a3, s32 a4, u32 a5, u32 a6, s32 a7);
s32 DWCi_AcceptReservation(u32 a0);
void DWCi_HandleMatchCommandError(s32 p0);
s32 DWCi_SendResvCommand(u32 a0, s32 a1);
s32 DWCi_SendResvCommandToFriend(s32 a0, s32 a1, s32 a2);
BOOL DWCi_RetryReserving(u32 a0);
s32 DWCi_CancelReservation(void);
BOOL DWCi_StartHostCancel(u32 a0, u32 a1);
void DWCi_CancelPreConnectedServerProcess(s32 a);
s32 DWCi_CancelPreConnectedClientProcess(void);
void DWCi_PostProcessConnection(u32 a0);
void DWCi_AddNewNodesOnComplete(void);
void DWCi_AddNewNodes(void);
void DWCi_AddNewNodesFullmesh(void);
s32 DWCi_StartMatchSync(void);
s32 DWCi_RequestNextClientLink(void);
void DWCi_DoCancelMatching(void);
void DWCi_FinishCancelMatching(void);
s32 DWCi_SendCancelToReservedClient(void);
void DWCi_RestartFromCancel(s32 a0);
void DWCi_CloseAllAndRestart(void);
s32 DWCi_RestartAfterWaitClose(void);
BOOL DWCi_CloseConnectionByProfileId(void *id);
void DWCi_CloseAllConnections(void);
BOOL DWCi_CloseClientsExcept(u32 mask);
void DWCi_SendMatchSynPacket(s32 a, u8 b);
BOOL DWCi_ProcessMatchSynTimeout(void);
BOOL DWCi_DropUnsyncedClients(void);
void DWCi_SendMatchSynAckToAll(void);
BOOL DWCi_SendCancelMatchSynCommand(u32 id, s32 type);
BOOL DWCi_ProcessCancelMatchSynCommand(u32 a, s32 b, u32 c);
BOOL DWCi_ProcessCancelMatchSynTimeout(void);
u8 DWCi_GetNewMatchKeyID(void);
void DWCi_ClearGameMatchKeys(void);
BOOL DWCi_IsProfileIdInMatchFriends(s32 v);
s32 DWCi_CheckServerKeys(void *p);
s32 DWCi_GetAidFromProfileId(void);
u32 DWCi_GetClientAidBitmap(BOOL self);
void DWCi_ResetPolling(void);
s32 DWCi_HandleGPError_dwc_match(s32 res);
s32 DWCi_HandleSBError(s32 res);
s32 DWCi_HandleQR2Error(s32 res);
s32 DWCi_HandleNNError(s32 res);
s32 DWCi_HandleNNResult(s32 res);
s32 DWCi_HandleGT2Error_dwc_match(s32 res);
void DWCi_SBCallback(void *list, s32 state, void *arg);
void DWCi_OnSBServerAdded(void);
BOOL DWCi_EvaluateServers(BOOL a0);
void DWCi_RandomizeServers(void);
void DWCi_QR2ServerKeyCallback(s32 key, u32 h);
void DWCi_QR2PlayerKeyCallback(void);
void DWCi_QR2TeamKeyCallback(void);
void DWCi_QR2KeyListCallback(s32 type, void *p);
s32 DWCi_QR2CountCallback(void);
void DWCi_QR2AddErrorCallback(void);
void DWCi_QR2PublicAddrCallback(s32 p0, s32 p1);
void DWCi_QR2NatnegCallback(u32 id);
void DWCi_ProcessGT2MatchCommand(const u8 *buf, s32 len);
void DWCi_QR2ClientMsgCallback(const u8 *buf, s32 len);
void DWCi_NNProgressCallback(void);
void DWCi_NNCompletedCallback(s32 a, u32 b, UnkAddr_02098b0c *addr, DWCNNInfo *req);
BOOL DWCi_ProcessNNFailure(BOOL ok);
BOOL DWCi_SendNewHostPolling(void);
s32 DWCi_IsSelfHost(void);
s32 DWCi_GetNewGroupId(void);
void DWCi_SetAttemptCallback(u32 a, const u8 *src, u32 c);
void DWCi_ChangeToServer(BOOL flag);
void DWCi_StartReservation(void);
void DWCi_GetNumConnectionHost(void);
s32 DWCi_SendAidBitmapToClients(BOOL a0);
BOOL DWCi_UpdateSuspendBitmap(u32 a0, u32 a1, u32 a2);
BOOL DWCi_StartMatching(void);
void DWCi_InitSuspendRequest(u32 a, u32 b, u32 c);
BOOL DWCi_RequestSuspendMatchAsync(u32 a, u32 b, u32 c);
BOOL DWCi_ProcessSuspendRequest(void);
BOOL DWCi_SendSuspendRequest(u32 a0);
BOOL DWCi_IsOwnSuspendValid(void);
s32 DWCi_IsServerDownStatus(void);
void DWCi_SetMatchCnt(u32 a);
s32 DWCi_GetMatchCnt(void);
void DWCi_SetMatchStatus(s32 p0);
void DWCi_SetHostState(s32 p0);
s32 DWCi_GetHostState(void);
s32 DWCi_CanMigrateHost(void);
void DWCi_ResetAllLastRecvTicks(void);
void DWCi_NodeInfoList_Clear(void);
s32 DWCi_NodeInfoList_GetCount(void);
BOOL DWCi_NodeInfoList_AddFront(DWCNode *e);
BOOL DWCi_NodeInfoList_AddBack(DWCNode *e);
BOOL DWCi_NodeInfoList_RemoveByAid(u8 aid);
BOOL DWCi_NodeInfoList_RemoveByProfileId(u32 key);
void DWCi_NodeInfoList_GetSelf(void);
s32 DWCi_NodeInfoList_GetHost(void);
s32 DWCi_NodeInfoList_GetByIndex(s32 p0);
W33Ent *DWCi_NodeInfoList_GetByProfileId(u32 key);
DWCNode *DWCi_NodeInfoList_GetByAid(u8 aid);
u8 DWCi_NodeInfoList_GetFreeAid(void);
s32 DWCi_NodeInfoList_IsUnconnected(void);
void DWCi_ClearNewNodeInfo(void);
void DWCi_IsNewNodeInfoValid(void);
void DWCi_ClearNodeInfo(s32 p0);
s32 DWCi_IsNodeInfoValid(u8 *p0);
u64 DWCi_GetNextMeshMakingTick(void);
BOOL DWCi_StopMeshMaking(void);
s32 DWCi_IsMatchUnlocked(void);
BOOL DWCi_IsMatchLocked(void);
s32 DWCi_GetTopologyType(void);
void DWCi_ClearStoppedMeshInfo(void);
void DWCi_FinishSuspendOnNewHost(void);
void DWCi_CallSuspendCallback(s32 x);
s32 DWCi_IsFullmeshTopology(void);
void DWCi_GetNodeCount(void);
u8 DWCi_IsBuddyStatusLocked(u8 *p);
const char *DWCi_GetResvDenyMessage(s32 code);
void DWCi_OnMatchStatusChange(void);
void DWCi_SetMatchProfileId(s32 p0);
void DWCi_RegisterReservedMatchKeys(void);
u64 _ll_udiv(u64 a, u64 b);

#ifdef __cplusplus
}
#endif

#ifdef PLATFORM_DC
/* No network on the Dreamcast, see dwc_account.h. */
static inline s32 DcNoWfc_DWC_GetMatchState(void) { return 0; }
#define DWC_GetMatchState DcNoWfc_DWC_GetMatchState
#endif

#endif /* LIBS_DWC_MATCH_DWC_MATCH_H */
