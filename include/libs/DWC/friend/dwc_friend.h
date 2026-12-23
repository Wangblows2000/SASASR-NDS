#ifndef LIBS_DWC_FRIEND_DWC_FRIEND_H
#define LIBS_DWC_FRIEND_DWC_FRIEND_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/gp/types.h"

typedef struct DWCFriendControl DWCFriendControl;
typedef struct DWCFriendData DWCFriendData;
typedef struct DWCFriendWork DWCFriendWork;
typedef struct DWCGHTTPRequest DWCGHTTPRequest;
typedef struct DWCGHTTPWork DWCGHTTPWork;
typedef struct DWCGamestats2DataHeader DWCGamestats2DataHeader;
typedef struct DWCGamestats2InitData DWCGamestats2InitData;
typedef struct DWCGamestats2Work DWCGamestats2Work;
typedef struct DWCLoginControl DWCLoginControl;
typedef struct DWCRnkGetParam DWCRnkGetParam;
typedef struct DWCUserData DWCUserData;
typedef struct GPConnectResponseArg GPConnectResponseArg;
typedef struct GPGetInfoResponseArg GPGetInfoResponseArg;
typedef struct GPGetReverseBuddiesListResponseArg GPGetReverseBuddiesListResponseArg;
typedef struct GPProfileSearchResponseArg GPProfileSearchResponseArg;
typedef struct UnkCtx_0212043c UnkCtx_0212043c;
typedef struct UnkEnt93_020902fc UnkEnt93_020902fc;
typedef struct UnkMsg_02090628 UnkMsg_02090628;
typedef struct UnkMsg_02090768 UnkMsg_02090768;
typedef struct UnkRec_02090768 UnkRec_02090768;
typedef struct UnkRes93_020902fc UnkRes93_020902fc;
typedef struct UnkRes93_02090494 UnkRes93_02090494;
typedef struct UnkStruct93_0212043c UnkStruct93_0212043c;
typedef struct UnkStruct_0212043c_DWCi_GPGetInfoCallback_RecvBuddyAuth UnkStruct_0212043c_DWCi_GPGetInfoCallback_RecvBuddyAuth;

typedef enum DWCError {
    DWC_ERROR_AUTH_ANY = 2,
    DWC_ERROR_NETWORK = 6,
    DWC_ERROR_GHTTP_ANY = 7
} DWCError;

typedef enum DWCGamestats2State {
    GAMESTATS2_STATE_CANCELLED = 0,
    GAMESTATS2_STATE_ERROR = 1,
    GAMESTATS2_STATE_SHUTDOWN = 2,
    GAMESTATS2_STATE_INITIALIZED = 3,
    GAMESTATS2_STATE_CHALLENGE_READY = 4,
    GAMESTATS2_STATE_CHALLENGE_WAIT = 5,
    GAMESTATS2_STATE_REQUEST_READY = 6,
    GAMESTATS2_STATE_REQUEST_WAIT = 7,
    GAMESTATS2_STATE_COMPLETED = 8
} DWCGamestats2State;

typedef enum DWCGamestats2Result {
    GAMESTATS2_OK = 0,
    GAMESTATS2_ERROR_NOMEMORY = 2,
    GAMESTATS2_ERROR_INVALID_KEY = 3
} DWCGamestats2Result;

typedef enum DWCGamestats2Server {
    GAMESTATS2_SERVER_RELEASE = 0,
    GAMESTATS2_SERVER_DEVELOP = 1,
    GAMESTATS2_SERVER_PRIVATE = 2
} DWCGamestats2Server;

typedef enum DWCRnkError {
    DWC_RNK_SUCCESS = 0,
    DWC_RNK_IN_ERROR = 1,
    DWC_RNK_ERROR_INVALID_PARAMETER = 2,
    DWC_RNK_ERROR_INIT_ALREADYINITIALIZED = 3,
    DWC_RNK_ERROR_INIT_INVALID_USERDATA = 6,
    DWC_RNK_ERROR_PUT_NOTREADY = 7,
    DWC_RNK_ERROR_PUT_INVALID_KEY = 8,
    DWC_RNK_ERROR_PUT_NOMEMORY = 9,
    DWC_RNK_ERROR_GET_NOTREADY = 10,
    DWC_RNK_ERROR_GET_INVALID_KEY = 11,
    DWC_RNK_ERROR_GET_NOMEMORY = 12,
    DWC_RNK_PROCESS_NOTREADY = 14,
    DWC_RNK_PROCESS_TIMEOUT = 15,
    DWC_RNK_ERROR_INVALID_MODE = 16,
    DWC_RNK_ERROR_NOTCOMPLETED = 17,
    DWC_RNK_ERROR_EMPTY_RESPONSE = 18
} DWCRnkError;

typedef enum DWCRnkState {
    DWC_RNK_STATE_UNINITIALIZED = 0,
    DWC_RNK_STATE_INITIALIZED = 1,
    DWC_RNK_STATE_PUT_ASYNC = 2,
    DWC_RNK_STATE_GET_ASYNC = 3,
    DWC_RNK_STATE_COMPLETED = 4,
    DWC_RNK_STATE_TIMEOUT = 5,
    DWC_RNK_STATE_ERROR = 6
} DWCRnkState;

typedef enum DWCRnkGetMode {
    DWC_RNK_GET_MODE_NEAR_HI = 4,
    DWC_RNK_GET_MODE_NEAR_LOW = 5
} DWCRnkGetMode;

typedef enum DWCFriendState {
    DWC_FRIEND_STATE_INIT = 0,
    DWC_FRIEND_STATE_UPDATING = 1,
    DWC_FRIEND_STATE_UPDATED = 2
} DWCFriendState;

typedef enum DWCFriendUpdateStep {
    DWC_FRIEND_UPDATE_SYNC = 0,
    DWC_FRIEND_UPDATE_REQUEST = 1,
    DWC_FRIEND_UPDATE_SEARCHING = 2,
    DWC_FRIEND_UPDATE_DONE = 3
} DWCFriendUpdateStep;

typedef enum DWCLoginState {
    DWC_LOGIN_STATE_INIT = 0,
    DWC_LOGIN_STATE_REMOTE_AUTH = 1,
    DWC_LOGIN_STATE_CONNECTING = 2,
    DWC_LOGIN_STATE_FIRST_CONNECT = 3,
    DWC_LOGIN_STATE_CHECK_NAME = 4,
    DWC_LOGIN_STATE_CONNECTED = 5
} DWCLoginState;

typedef void (*DWCUpdateServersCallback)(s32 error, BOOL isChanged, void *param);

typedef void (*DWCFriendStatusCallback)(s32 index, u8 status, const char *statusString, void *param);

typedef void (*DWCDeleteFriendListCallback)(s32 deletedIndex, s32 srcIndex, void *param);

typedef void (*DWCBuddyFriendCallback)(s32 index, void *param);

struct DWCFriendControl {
    /* 000 */ s32 state;  /* DWCFriendState */
    /* 004 */ void **gpConnection;  /* GPConnection *, DWC match work +1c */
    /* 008 */ u32 gpProcessCount;  /* the update starts after more than 7 calls */
    /* 00c */ u64 lastGpProcessTick;  /* 300 ms interval; aligned to 4 only, two words in the init */
    /* 014 */ s32 friendListLen;  /* 64 in this game */
    /* 018 */ DWCFriendData *friendList;
    /* 01c */ u8 updateIndex;  /* next friend to handle */
    /* 01d */ u8 isListChanged;  /* passed to the update callback */
    /* 01e */ u8 updateStep;  /* DWCFriendUpdateStep */
    /* 01f */ u8 updateLevel;  /* 2 = ask for the reverse buddies and finish */
    /* 020 */ u32 persState;  /* tentative: != 0 runs the stats connection; only set to 0 here */
    /* 024 */ u32 unk_24;
    /* 028 */ const u16 *playerName;  /* DWC match work +30, 26 characters, filled by DWC_LoginAsync */
    /* 02c */ DWCUpdateServersCallback updateCallback;
    /* 030 */ void *updateParam;
    /* 034 */ DWCFriendStatusCallback statusCallback;
    /* 038 */ void *statusParam;
    /* 03c */ DWCDeleteFriendListCallback deleteCallback;
    /* 040 */ void *deleteParam;
    /* 044 */ DWCBuddyFriendCallback buddyCallback;
    /* 048 */ void *buddyParam;
    /* 04c */ u32 unk_4c[4];  /* cleared, never read */
    /* 05c */ s32 *profileList;  /* DWC_Alloc(4), argument of the reverse buddy request */
};

struct DWCFriendData {
    /* 000 */ u32 word0;  /* bits 0..10 high part of the user id, bits 11..31 flags */
    /* 004 */ u32 word1;  /* type 1: low part of the user id; type 2: friend key low; type 3: profile id */
    /* 008 */ u32 word2;  /* type 1: player id; type 2: friend key high */
};

struct DWCFriendWork {
    /* 000 */ BOOL isStatsCloseRequested;  /* tentative: close the stats connection after PersistThink; never set to 1 here */
    /* 004 */ BOOL isInStatsThink;  /* 1 while PersistThink runs */
    /* 008 */ u32 unk_8;
    /* 00c */ DWCFriendControl *control;
    /* 010 */ BOOL isStatsClosing;  /* 1 during the shutdown of the stats connection; never read */
};

typedef void (*DWCGHTTPCompletedCallback)(const char *buffer, s32 length, s32 result, void *param);

typedef void (*DWCGHTTPProgressCallback)(s32 state, const char *buffer, s32 length, s32 bytesReceived,
                                         s32 totalSize, void *param);

struct DWCGHTTPRequest {
    /* 000 */ void *param;  /* 00..0f copied from the caller's block (UnkHdr_0208eeb0) */
    /* 004 */ DWCGHTTPCompletedCallback completedCallback;
    /* 008 */ DWCGHTTPProgressCallback progressCallback;
    /* 00c */ BOOL isBufferClear;  /* TRUE: free the buffer after the callback */
    /* 010 */ void *buffer;  /* DWC_Alloc(4), NULL if GameSpy makes the buffer */
    /* 014 */ s32 requestId;  /* result of ghttpGetEx */
    /* 018 */ struct DWCGHTTPRequest *next;
};

struct DWCGHTTPWork {
    /* 000 */ DWCGHTTPRequest *requestList;
    /* 004 */ s32 initCount;
};

struct DWCGamestats2DataHeader {
    /* 000 */ s32 profileId;
    /* 004 */ s32 length;
};

struct DWCGamestats2InitData {
    /* 000 */ char secretKey [0x14];
    /* 014 */ char randMul [8];  /* four hex numbers of 8 digits */
    /* 01c */ char randAdd [8];
    /* 024 */ char randMod [8];
    /* 02c */ char checksumMask [8];
    /* 034 */ char gameName [1];  /* zero-terminated */
};

typedef BOOL (*DWCGamestats2ValidateFn)(void *response, s32 length);

struct DWCGamestats2Work {
    /* 000 */ s32 state;  /* DWCGamestats2State */
    /* 004 */ BOOL isInitialized;  /* set by init, cleared by shutdown */
    /* 008 */ s32 requestId;  /* GHTTP request, -1 = none */
    /* 00c */ BOOL isKeyValid;  /* set by 0208e484 when all parameters passed the check */
    /* 010 */ char gameName [0x20];  /* data_0210e9f4; strlen below 20h */
    /* 030 */ char secretKey [0x14];  /* data_0210ea14; 20 characters, not terminated */
    /* 044 */ u32 randMul;  /* (randMul - 5) & 7 must be 0 */
    /* 048 */ u32 randAdd;  /* must be odd */
    /* 04c */ u32 randMod;  /* must be a power of two */
    /* 050 */ u32 checksumMask;  /* XORed with the byte sum in front of the data */
    /* 054 */ char *url;  /* DWC_Alloc(8), whole request */
    /* 058 */ char *urlHash;  /* 40 hash characters inside url */
    /* 05c */ char *urlData;  /* behind "&data=" inside url */
    /* 060 */ void *response;  /* reply buffer of GHTTP, freed with DWCi_GsFree */
    /* 064 */ s32 responseLength;
    /* 068 */ u8 *payload;  /* start of the checked reply */
    /* 06c */ s32 payloadLength;  /* reply length minus 40 */
    /* 070 */ DWCGamestats2ValidateFn validateCallback;
};

typedef void (*DWCiLoginCallback)(s32 error, s32 profileId, void *param);

struct DWCLoginControl {
    /* 000 */ void **gpConnection;
    /* 004 */ s32 state;  /* DWCLoginState */
    /* 008 */ s32 productId;  /* 2nd argument of DWC_InitFriendsMatch; only stored */
    /* 00c */ u32 gameCode;  /* DWCUserData.gameCode */
    /* 010 */ const u16 *playerName;  /* in-game name for the authentication */
    /* 014 */ DWCiLoginCallback callback;
    /* 018 */ void *param;
    /* 01c */ DWCUserData *userData;
    /* 020 */ u8 unk_20[0x10];
    /* 030 */ BOOL isConnecting;  /* the 60 s timer runs */
    /* 034 */ u64 connectTick;  /* aligned to 4 only */
    /* 03c */ DWCFriendData tempLoginId;  /* login id of a first login */
    /* 048 */ char authToken [0x100];
    /* 148 */ char partnerChallenge [0x100];
    /* 248 */ char userName [0x15];  /* DWCi_Acc_LoginIdToUserName; +251 (userName + 9) is sent as gsbrcd */
    /* 25d */ u8 pad_25d[3];
};

struct DWCRnkGetParam {
    /* 000 */ u32 size;  /* bytes that follow: 8 order, 0xc lists, 0x10c friends */
    /* 004 */ u32 sort;  /* 0 or 1 */
    /* 008 */ u32 limit;  /* mode 1: 1..30, 2/4/5: 2..30, 3: 2..65; mode 0: "since" is here */
    /* 00c */ u32 since;  /* always 0 in this game */
    /* 010 */ u32 friends[64];  /* profile ids, mode 3 only */
};

struct GPConnectResponseArg {
    /* 000 */ GPResult result;
    /* 004 */ GPProfile profile;
    /* 008 */ char uniquenick [21];  /* only cleared here; member from the SDK header */
    /* 01d */ u8 pad_1d[3];
};

struct GPGetInfoResponseArg {
    /* 000 */ GPResult result;
    /* 004 */ GPProfile profile;
    /* 008 */ char nick [31];
    /* 027 */ char uniquenick [21];
    /* 03c */ char email [51];
    /* 06f */ char firstname [31];
    /* 08e */ char lastname [31];
    /* 0ad */ char homepage [76];
    /* 0f9 */ u8 pad_f9[0x3];
    /* 0fc */ int icquin;
    /* 100 */ char zipcode [11];
    /* 10b */ char countrycode [3];
    /* 10e */ u8 pad_10e[0x2];
    /* 110 */ float longitude;
    /* 114 */ float latitude;
    /* 118 */ char place [128];
    /* 198 */ int birthday;
    /* 19c */ int birthmonth;
    /* 1a0 */ int birthyear;
    /* 1a4 */ GPEnum sex;
    /* 1a8 */ GPEnum publicmask;
    /* 1ac */ char aimname [51];
    /* 1df */ u8 pad_1df[0x1];
    /* 1e0 */ int pic;
    /* 1e4 */ int occupationid;
    /* 1e8 */ int industryid;
    /* 1ec */ int incomeid;
    /* 1f0 */ int marriedid;
    /* 1f4 */ int childcount;
    /* 1f8 */ int interests1;
    /* 1fc */ int ownership1;
    /* 200 */ int conntypeid;
};

struct GPGetReverseBuddiesListResponseArg {
    /* 000 */ s32 result;
    /* 004 */ s32 numProfiles;
    /* 008 */ struct { s32 profile; u8 unk_4[0x18]; } *profiles;  /* 0x1c each */
};

struct GPProfileSearchResponseArg {
    /* 000 */ s32 result;
    /* 004 */ s32 numMatches;
    /* 008 */ u32 more;  /* GP_MORE or GP_DONE; written GP_DONE to stop the search */
    /* 00c */ struct { s32 profile; u8 unk_4[0xa8]; } *matches;  /* 0xac each */
};

struct UnkCtx_0212043c {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    s32 count;      /* 0x14 */
    u8 *items;      /* 0x18, 12-byte entries */
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 unk1F;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u32 unk4C;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u32 unk5C;
};

struct UnkStruct93_0212043c {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    DWCFriendControl *ctx; /* 0x0c */
};

struct UnkStruct_0212043c_DWCi_GPGetInfoCallback_RecvBuddyAuth {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    UnkCtx_0212043c *ctx; /* 0x0c */
};

struct UnkMsg_02090628 {
    s32 f0;
    s32 f4;
    u8 pad8[0x86];
    char name[1];   /* 0x8e */
};

struct UnkRes93_02090494 {
    s32 result;     /* 0x00 */
    u32 id;         /* 0x04 */
    u8 pad8[0x86];
    char name[9];   /* 0x8e */
    char addr[4];   /* 0x97 */
};

struct UnkRec_02090768 {
    s32 key;
    u8 pad[0x18];
};

struct UnkMsg_02090768 {
    s32 f0;
    s32 count;
    UnkRec_02090768 *recs;
};

struct UnkEnt93_020902fc {
    u32 id;
    u8 pad4[0xa8];
};

struct UnkRes93_020902fc {
    s32 result;             /* 0x0 */
    s32 count;              /* 0x4 */
    u32 status;             /* 0x8 */
    UnkEnt93_020902fc *ents; /* 0xc */
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_0210eba4[];
extern char data_0210eba8[];
extern u8 data_0210ebac[];
extern char data_0210ebb0[];
extern UnkStruct_0212043c_DWCi_GPGetInfoCallback_RecvBuddyAuth sWork_dwc_friend;

void DWC_GetFriendStatus(s32 p0, s32 p1);
u8 DWC_GetFriendStatusSC(u32 a0, u8 *o1, u8 *o2, char *o3);
void DWC_GetFriendStatusData(s32 p0, s32 p1, s32 p2);
u8 DWC_GetFriendStatusDataSC(u32 a0, u8 *a1, u8 *a2, u32 a3, s32 *out);
BOOL DWC_SetOwnStatusData(u32 a0, u32 a1);
s32 DWC_CanChangeFriendList(void);
void DWC_DeleteBuddyFriendData(void *a0);
s32 DWC_SetBuddyFriendCallback(s32 p0, s32 p1);
void DWCi_FriendInit(UnkCtx_0212043c *ctx, u32 a1, u32 a2, u8 *items, s32 count);
void DWCi_FriendProcess(void);
BOOL DWCi_IsUpdatingServers(void);
void DWCi_UpdateServersAsync(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3);
void DWCi_StopFriendProcess(s32 err, s32 code);
void DWCi_GPRecvBuddyRequestCallback(s32 p0, u8 *p1);
s32 DWCi_GPRecvBuddyAuthCallback(s32 p0, u8 *p1);
void DWCi_GPRecvBuddyStatusCallback(u32 a0, u32 *a1);
s32 DWCi_GetFriendListLen(void);
s32 DWCi_GetProfileIDFromList(s32 i);
s32 DWCi_GetFriendListIndex(s32 id);
void DWCi_InitGPProcessCount(void);
s32 DWCi_SetGPStatus(u32 a0, u8 *a1, u8 *a2);
void DWCi_CallBuddyFriendCallback(s32 i);
void DWCi_ShutdownFriend(void);
s32 DWCi_GPProcess(void);
void DWCi_CloseFriendProcess(void);
void DWCi_UpdateFriendRequests(DWCFriendData *items, s32 count);
void DWCi_EndUpdateServers(void);
void DWCi_DeleteFriendFromList(s32 p0, s32 p1, s32 p2);
BOOL DWCi_RemoveDuplicateFriend(u8 *items, s32 n, s32 id);
s32 DWCi_RemoveAllDuplicateFriends(DWCFriendData *tab, s32 n, s32 key);
s32 DWCi_GPSendBuddyRequest(s32 p0);
BOOL DWCi_GetFriendBuddyStatus(s32 id, void *out);
s32 DWCi_HandleGPError_dwc_friend(s32 code);
void DWCi_GPProfileSearchCallback(u32 a0, UnkRes93_020902fc *res, u8 idx);
void DWCi_GPGetInfoCallback_RecvBuddyRequest(u32 a0, UnkRes93_02090494 *res);
void DWCi_GPGetInfoCallback_RecvBuddyAuth(void *unused, UnkMsg_02090628 *m);
s32 DWCi_GetPersState(void);
void DWCi_SetStatsClosing(void);
void DWCi_ClearStatsClosing(void);
void DWCi_GPGetReverseBuddiesListCallback(void *unused, UnkMsg_02090768 *m);

#ifdef __cplusplus
}
#endif

#ifdef PLATFORM_DC
/* No network on the Dreamcast, see dwc_account.h. */
static inline void DcNoWfc_DWC_DeleteBuddyFriendData(void *a) {  }
#define DWC_DeleteBuddyFriendData DcNoWfc_DWC_DeleteBuddyFriendData
#endif

#endif /* LIBS_DWC_FRIEND_DWC_FRIEND_H */
