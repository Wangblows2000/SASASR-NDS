#ifndef LIBS_GAMESPY_SERVERBROWSING_SB_SERVERLIST_H
#define LIBS_GAMESPY_SERVERBROWSING_SB_SERVERLIST_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/common/darray.h"

typedef struct Bytes_020b3b0c Bytes_020b3b0c;
typedef struct KeyInfo KeyInfo;
typedef struct SBKeyValuePair SBKeyValuePair;
typedef struct SBRefString SBRefString;
typedef struct SBServerList SBServerList;
typedef struct SortInfo SortInfo;
typedef struct UnkCtx_020b366c UnkCtx_020b366c;
typedef struct UnkCtx_020b36f0 UnkCtx_020b36f0;
typedef struct UnkCtx_020b3760 UnkCtx_020b3760;
typedef struct UnkItem_020b3640 UnkItem_020b3640;
typedef struct UnkStruct_020b387c UnkStruct_020b387c;
typedef struct UnkStruct_020b3a00 UnkStruct_020b3a00;
typedef struct UnkStruct_020b3ba0 UnkStruct_020b3ba0;
typedef struct UnkStruct_020b3cac UnkStruct_020b3cac;
typedef struct UnkStruct_020b4034 UnkStruct_020b4034;
typedef struct UnkStruct_020b40f8 UnkStruct_020b40f8;
typedef struct UnkStruct_020b489c UnkStruct_020b489c;
typedef struct UnkStruct_020b4c28_addr UnkStruct_020b4c28_addr;
typedef struct UnkStruct_020b4c28_port UnkStruct_020b4c28_port;
typedef struct _SBServer _SBServer;
typedef struct _SBServer *SBServer;

#define SERVER_LIST_REQUEST        0      /* 020b3cac third byte of the request */
#define SEND_MESSAGE_REQUEST       2      /* 020b4c28 */
#define LIST_PROTOCOL_VERSION      1      /* 020b3cac fourth byte */
#define LIST_ENCODING_VERSION      3      /* 020b3cac fifth byte */
#define LIST_CHALLENGE_LEN         8
#define MAX_POPULAR_VALUES         255
#define MAX_LIST_FIELD_LEN         0x100  /* limit of field list and filter, else sbe_paramerror */
#define INCOMING_BUFFER_SIZE       0x1000
#define MSPORT2                    28910  /* 70eeh, TCP port of the list server */
#define NUM_MASTER_SERVERS         20     /* StringHash(gamename) % 20 goes into the host name */
#define LAN_SEARCH_TIME            2000   /* ms, 020b4d54 */
#define MAX_MAPLOOP_STRINGS        16
#define CRYPT_HEADER_XOR           0xec   /* first byte ^ ech + 2 = header length */
#define SERVER_KEY_XOR             0xea   /* key length byte ^ eah */
#define REF_STR_BUCKETS            100    /* 020b27f0, chain size 2 */
#define SERVER_KEY_BUCKETS         8      /* 020b2ddc, chain size 4 */
#define QR2_USE_QUERY_CHALLENGE 0x80   /* SBServerList.backendgameflags */

typedef enum SBServerFlags {
    UNSOLICITED_UDP_FLAG = 1,
    PRIVATE_IP_FLAG = 2,
    CONNECT_NEGOTIATE_FLAG = 4,
    ICMP_IP_FLAG = 8,
    NONSTANDARD_PORT_FLAG = 16,
    NONSTANDARD_PRIVATE_PORT_FLAG = 32,
    HAS_KEYS_FLAG = 64,
    HAS_FULL_RULES_FLAG = 128
} SBServerFlags;

typedef enum SBServerStateFlags {
    STATE_BASICKEYS = 1,
    STATE_FULLKEYS = 2,
    STATE_PENDINGBASICQUERY = 4,
    STATE_PENDINGFULLQUERY = 8,
    STATE_QUERYFAILED = 16,
    STATE_PENDINGICMPQUERY = 32,
    STATE_VALIDPING = 64,
    STATE_PENDINGQUERYCHALLENGE = 128
} SBServerStateFlags;

typedef enum SBKeyType {
    KEYTYPE_STRING = 0,
    KEYTYPE_BYTE = 1,
    KEYTYPE_SHORT = 2
} SBKeyType;

typedef enum SBUpdateOptions {
    SEND_FIELDS_FOR_ALL = 1,
    NO_SERVER_LIST = 2,
    ALTERNATE_SOURCE_IP = 8,
    LIMIT_RESULT_COUNT = 128
} SBUpdateOptions;

typedef enum SBAdHocMessage {
    PUSH_KEYS_MESSAGE = 1,
    PUSH_SERVER_MESSAGE = 2,
    KEEPALIVE_MESSAGE = 3,
    DELETE_SERVER_MESSAGE = 4,
    MAPLOOP_MESSAGE = 5,
    PLAYERSEARCH_MESSAGE = 6
} SBAdHocMessage;

typedef enum SBError {
    sbe_noerror = 0,
    sbe_socketerror = 1,
    sbe_dnserror = 2,
    sbe_connecterror = 3,
    sbe_dataerror = 4,
    sbe_allocerror = 5,
    sbe_paramerror = 6
} SBError;

typedef enum SBState {
    sb_disconnected = 0,
    sb_listxfer = 1,
    sb_querying = 2,
    sb_connected = 3
} SBState;

typedef enum SBServerListState {
    sl_lanbrowse = 0,
    sl_disconnected = 1,
    sl_connected = 2,
    sl_mainlist = 3
} SBServerListState;

typedef enum SBListParseState {
    pi_cryptheader = 0,
    pi_fixedheader = 1,
    pi_keylist = 2,
    pi_uniquevaluelist = 3,
    pi_servers = 4,
    pi_finished = 5
} SBListParseState;

typedef enum SBListCallbackReason {
    slc_serveradded = 0,
    slc_serverupdated = 1,
    slc_serverdeleted = 2,
    slc_initiallistcomplete = 3,
    slc_disconnected = 4,
    slc_queryerror = 5,
    slc_publicipdetermined = 6,
    slc_serverchallengereceived = 7
} SBListCallbackReason;

typedef enum SBQueryType {
    QTYPE_BASIC = 0,
    QTYPE_FULL = 1,
    QTYPE_ICMP = 2
} SBQueryType;

typedef enum SBCompareMode {
    sbcm_int = 0,
    sbcm_float = 1,
    sbcm_strcase = 2,
    sbcm_stricase = 3
} SBCompareMode;

struct KeyInfo {
    /* 000 */ const char *keyName;  /* shared string */
    /* 004 */ int keyType;  /* SBKeyType */
};

struct SBKeyValuePair {
    /* 000 */ const char *key;  /* shared string */
    /* 004 */ const char *value;  /* shared string */
};

struct SBRefString {
    /* 000 */ const char *str;  /* owned copy (goastrdup) */
    /* 004 */ int refcount;  /* removed at 0 */
};

struct SortInfo {
    /* 000 */ char sortkey [0x100];
    /* 100 */ SBCompareMode comparemode;
};

typedef int SBBool;

struct SBServerList {
    /* 000 */ SBServerListState state;
    /* 004 */ DArray servers;  /* SBServer */
    /* 008 */ DArray keylist;  /* KeyInfo, NULL when none */
    /* 00c */ char queryforgamename [0x24];  /* also selects the master server */
    /* 030 */ char queryfromgamename [0x24];
    /* 054 */ char queryfromkey [0x20];  /* secret key, mixed into the crypt key */
    /* 074 */ s8 mychallenge[8];  /* random, replaced by the crypt key */
    /* 07c */ u8 *inbuffer;  /* 1000h bytes, NULL when disconnected */
    /* 080 */ int inbufferlen;
    /* 084 */ const char *popularvalues[255];  /* shared strings, index byte in server records */
    /* 480 */ int numpopularvalues;
    /* 484 */ int expectedelements;  /* number of keys or popular values, -1 = not read yet */
    /* 488 */ void (*ListCallback)(struct SBServerList *slist, SBListCallbackReason reason, SBServer server, void *instance);
    /* 48c */ void (*MaploopCallback)(struct SBServerList *slist, SBServer server, u32 time, int count, char **strings, void *instance);
    /* 490 */ void (*PlayerSearchCallback)(struct SBServerList *slist, char *name, u32 ip, u16 port, u32 time, char *gamename, void *instance);  /* never set in this program */
    /* 494 */ void *instance;  /* the ServerBrowser, passed to all three callbacks */
    /* 498 */ SortInfo currsortinfo;
    /* 59c */ SortInfo prevsortinfo;  /* used when the current key is equal */
    /* 6a0 */ SBBool sortascending;
    /* 6a4 */ u32 mypublicip;  /* network order, from the list header */
    /* 6a8 */ u32 srcip;  /* always 0 here, sent with option 8 */
    /* 6ac */ u16 defaultport;  /* network order, ffff = an error text follows */
    /* 6ae */ u16 pad_6ae;
    /* 6b0 */ const char *lasterror;
    /* 6b4 */ int slsocket;  /* 6b4 -1 = none */
    /* 6b8 */ u32 lanstarttime;  /* ms */
    /* 6bc */ int fromgamever;  /* sent little-endian */
    /* 6c0 */ u8 cryptkey[0x108];  /* GOACryptState, seg46 */
    /* 7c8 */ u32 queryoptions;  /* SBUpdateOptions of the last request */
    /* 7cc */ SBListParseState pstate;
    /* 7d0 */ u16 backendgameflags;  /* host order, from the crypt header; bit 80h = query challenge */
    /* 7d2 */ u16 pad_7d2;
    /* 7d4 */ const char *mLanAdapterOverride;  /* only cleared; name by position in the SDK struct, tentative */
    /* 7d8 */ u8 pad_7d8[0x4];
};

struct UnkStruct_020b4034 {
    u8 pad0[8];
    void *list;
};

struct Bytes_020b3b0c { u8 b[4]; };

struct UnkStruct_020b40f8 {
    u8 pad0[8];
    void *keys;
    u8 padc[0x84 - 0xc];
    const char *strs[0x100];
    u8 pad484[0x6ac - 0x484];
    u16 port;
};

struct UnkStruct_020b489c {
    u8 pad0[0x48c];
    void (*cb)(struct UnkStruct_020b489c *, void *, u32, s32, char **, void *);
    u8 pad490[4];
    void *cbArg;
};

struct UnkCtx_020b3760 {
    u8 pad[0x7d8];
    void *head;
};

struct UnkStruct_020b4c28_addr {
    u8 b[4];
};

struct UnkStruct_020b4c28_port {
    u8 b[2];
};

struct UnkCtx_020b36f0 {
    u8 pad[0x7d8];
    void *head;
};

struct UnkItem_020b3640 {
    void *p;
};

struct UnkStruct_020b3cac {
    s32 state;
    u8 pad4[8];
    char fc[0x24];
    char f30[0x44];
    u8 f74[8];
    void *buf;
    s32 buflen;
    u8 pad84[0x6a8 - 0x84];
    u32 f6a8;
    u8 pad6ac[8];
    s32 sock;
    u8 pad6b8[4];
    u32 f6bc;
    u8 pad6c0[0x7c8 - 0x6c0];
    u32 flags;
    u32 f7cc;
};

struct UnkCtx_020b366c {
    u32 f0;
    void *list;
};

struct UnkStruct_020b387c {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    char fc[0x24];
    char f30[0x24];
    char f54[0x28];
    s32 f7c;
    s32 f80;
    u8 pad84[0x3fc];
    s32 f480;
    s32 f484;
    s32 f488;
    s32 f48c;
    u8 pad490[4];
    s32 f494;
    u8 f498[0x104];
    u8 f59c[0x108];
    s32 f6a4;
    s32 f6a8;
    u8 pad6ac[8];
    s32 f6b4;
    u8 pad6b8[4];
    s32 f6bc;
    u8 pad6c0[0x110];
    u16 f7d0;
    u8 pad7d2[2];
    s32 f7d4;
};

struct UnkStruct_020b3a00 {
    u8 pad0[0xc];
    char fc[0x6a8];
    s32 f6b4;
};

struct UnkStruct_020b3ba0 {
    u8 pad0[0x74];
    s8 buf[8];
};

#ifdef __cplusplus
extern "C" {
#endif

extern const char *sQueryErrorPrefix_sb_serverlist;
extern u8 data_021136a4[];
extern char data_021136a8[];
extern u8 data_021136c4[];
extern s32 SBNullServer;
extern SBKeyValuePair SBOverrideMasterServer;

s32 PrevSortKeyCompare(void *a, void *b);
s32 IntKeyCompare(void **pa, void **pb);
s32 FloatKeyCompare(void **pa, void **pb);
s32 StrCaseKeyCompare(void **pa, void **pb);
s32 StrNoCaseKeyCompare(void **pa, void **pb);
void SBServerListSort(SBServerList *c, s32 ascending, SortInfo s);
void SBServerListAppendServer(SBServerList *c, UnkItem_020b3640 item);
s32 SBServerListFindServer(UnkCtx_020b366c *c, u32 v);
s32 SBServerListFindServerByIP(SBServerList *c, u32 addr, u16 port);
void SBServerListAddToDeadList(UnkCtx_020b36f0 *c, void *p);
void SBServerListRemoveAt(u8 *p0, s32 p1);
void SBServerListCount(u8 *p0);
s32 SBServerListNth(u8 *p0);
void SBFreeDeadList(UnkCtx_020b3760 *c);
void SBServerListClear(SBServerList *c);
void SBAllocateServerList(u8 *p0);
char *SBRefStr(void *a, char *s);
void SBReleaseStr(void *p, u32 key);
s32 NTSLengthSB(const s8 *s, s32 n);
void SBServerListInit(UnkStruct_020b387c *c, const char *s1, const char *s2, const char *s3, s32 a4, BOOL force, s32 a6, s32 a7);
void ErrorDisconnect(SBServerList *o);
u32 StringHash_sb_serverlist(const char *s, u32 n);
s32 ServerListConnect(UnkStruct_020b3a00 *c);
void BufferAddNTS(char **dst, const char *s, u32 *cnt);
void BufferAddByte(u8 *p0, s32 p1, u8 *p2);
void BufferAddInt(u8 **dst, Bytes_020b3b0c v, u32 *cnt);
void BufferAddIntLE(u8 **dst, u32 v, u32 *cnt);
void BufferAddData(u8 *p0, s32 p1, s32 p2, u8 *p3);
void SetupListChallenge(UnkStruct_020b3ba0 *o);
int SendWithRetry(SBServerList *o, void *a, int b);
s32 SBServerListConnectAndQuery(UnkStruct_020b3cac *c, const char *a, const char *b, u32 flags, u32 extra);
void FreePopularValues(SBServerList *o);
void FreeKeyList(SBServerList *o);
void SBServerListDisconnect(u8 *p0);
void SBServerListCleanup(u8 *p0);
void InitCryptKey(SBServerList *o, const s8 *key, int n);
int ServerSizeForFlags(u32 flags);
BOOL FullRulesPresent(s8 *s, int n);
BOOL AllKeysPresent(UnkStruct_020b4034 *o, u8 *p, int n);
void ParseServerIPPort(u8 *ctx, const u8 *buf, s32 len, u8 *out, u16 *out2);
s32 ParseServer(UnkStruct_020b40f8 *c, void *srv, char *data, s32 len, s32 usestrs);
s32 IncomingServerParse(void *c, u8 *buf, s32 len);
void SBSetLastListErrorPtr(s32 p0, s32 p1);
s32 ProcessMainListData(SBServerList *c);
int ProcessPushKeyList(SBServerList *o, u8 *p, int n);
s32 ProcessPlayerSearch(SBServerList *c, u8 *buf, s32 len);
s32 ProcessMaploop(UnkStruct_020b489c *c, u8 *buf, s32 len);
int ProcessDeleteServer(void *o, u8 *p, int n);
int ProcessPushServer(SBServerList *o, u8 *p, int n);
s32 ProcessAdHocData(SBServerList *c);
int ProcessIncomingData(SBServerList *o);
int SBSendMessageToServer(SBServerList *o, UnkStruct_020b4c28_addr addr, UnkStruct_020b4c28_port port, const void *buf, s32 len);
int SBSendNatNegotiateCookieToServer(void *o, u32 ip, u32 port, u32 val);
s32 ProcessLanData(SBServerList *c);
int SBListThink(SBServerList *o);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_SERVERBROWSING_SB_SERVERLIST_H */
