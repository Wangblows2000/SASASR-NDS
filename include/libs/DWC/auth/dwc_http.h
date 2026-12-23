#ifndef LIBS_DWC_AUTH_DWC_HTTP_H
#define LIBS_DWC_AUTH_DWC_HTTP_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/ac/ac_main.h"
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/DWC/auth/dwc_naslogin.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/ssl/ssl.h"

typedef struct CPSSslConnection CPSSslConnection;
typedef struct DWCAuthConsoleInfo DWCAuthConsoleInfo;
typedef struct DWCAuthGlobal DWCAuthGlobal;
typedef struct DWCAuthParam DWCAuthParam;
typedef struct DWCAuthResult DWCAuthResult;
typedef struct DWCAuthWork DWCAuthWork;
typedef struct DWCConntestServer DWCConntestServer;
typedef struct DWCHttp DWCHttp;
typedef struct DWCHttpBuffer DWCHttpBuffer;
typedef struct DWCHttpEntry DWCHttpEntry;
typedef struct DWCHttpEntryList DWCHttpEntryList;
typedef struct DWCHttpParam DWCHttpParam;
typedef struct DWCNetcheckGlobal DWCNetcheckGlobal;
typedef struct DWCNetcheckParam DWCNetcheckParam;
typedef struct DWCNetcheckWork DWCNetcheckWork;
typedef struct DWCNvramGlobal DWCNvramGlobal;
typedef struct DWCProfWork DWCProfWork;
typedef struct OSMutex OSMutex;
typedef struct OSThread OSThread;
typedef struct UnkCtx_020723d4 UnkCtx_020723d4;
typedef struct UnkCtx_02072b2c UnkCtx_02072b2c;
typedef struct UnkSsl_020723d4 UnkSsl_020723d4;
typedef struct UnkStruct_02072cf4 UnkStruct_02072cf4;
typedef struct UnkSub_020723d4 UnkSub_020723d4;
typedef struct W60Http_02072980 W60Http_02072980;
typedef struct W60Obj_02072094 W60Obj_02072094;

#define DWC_HTTP_STACK_SIZE   0x1000
#define DWC_HTTP_RECV_SIZE    0xb68
#define DWC_HTTP_SEND_SIZE    0x5ea
#define DWC_HTTP_RESULT_MAX   32
#define DWC_HTTP_DEFAULT_TIMEOUT 60000   /* ms, when timeout <= 0 */
#define CPS_CERT_OUTOFDATE 0x8000 /* set by auth_cert, removed by 020728b4 */

typedef enum DWCAuthServerType {
    DWC_AUTH_SERVER_TEST = 0,
    DWC_AUTH_SERVER_RELEASE = 1,
    DWC_AUTH_SERVER_DEV = 2
} DWCAuthServerType;

typedef enum DWCHttpResult {
    DWC_HTTP_RESULT_NONE = 0,
    DWC_HTTP_RESULT_SETUP_ERROR = 1,
    DWC_HTTP_RESULT_DNS_ERROR = 2,
    DWC_HTTP_RESULT_CONNECT_ERROR = 3,
    DWC_HTTP_RESULT_unk_4 = 4,
    DWC_HTTP_RESULT_IO_ERROR = 5,
    DWC_HTTP_RESULT_TIMEOUT = 6,
    DWC_HTTP_RESULT_ABORTED = 7,
    DWC_HTTP_RESULT_SUCCESS = 8
} DWCHttpResult;

typedef enum DWCHttpMethod {
    DWC_HTTP_METHOD_POST = 0,
    DWC_HTTP_METHOD_GET = 1
} DWCHttpMethod;

typedef enum DWCAuthError {
    DWC_AUTH_BUSY = 0,
    DWC_AUTH_E_MEMORY = 2,
    DWC_AUTH_E_HTTP_SETUP = 4,
    DWC_AUTH_E_CONSOLE_INFO = 5,
    DWC_AUTH_E_ADD_ITEM = 8,
    DWC_AUTH_E_DNS = 9,
    DWC_AUTH_E_CONNECT = 11,
    DWC_AUTH_E_NUMBER = 12,
    DWC_AUTH_E_HTTP = 13,
    DWC_AUTH_E_REPLY = 14,
    DWC_AUTH_E_SAVE_ID = 15,
    DWC_AUTH_E_ID_REFUSED = 16,
    DWC_AUTH_E_ID_REPLACED = 17,
    DWC_AUTH_E_SERVER = 18,
    DWC_AUTH_E_ABORTED = 20,
    DWC_AUTH_SUCCESS = 21,
    DWC_AUTH_E_NOT_CREATED = 22
} DWCAuthError;

typedef enum DWCNetcheckError {
    DWC_NETCHECK_BUSY = 0,
    DWC_NETCHECK_E_HTTP_SETUP = 1,
    DWC_NETCHECK_E_REPLY = 2,
    DWC_NETCHECK_E_HTTP = 3,
    DWC_NETCHECK_E_MEMORY = 4,
    DWC_NETCHECK_E_AUTH_CREATE = 5,
    DWC_NETCHECK_E_AUTH = 6,
    DWC_NETCHECK_E_HOTSPOT_LOGIN = 7,
    DWC_NETCHECK_E_ADD_ITEM = 8,
    DWC_NETCHECK_E_ITEM = 9,
    DWC_NETCHECK_E_STATUS = 10,
    DWC_NETCHECK_SUCCESS = 11
} DWCNetcheckError;

typedef enum DWCProfState {
    DWC_PROF_STATE_IDLE = 0,
    DWC_PROF_STATE_BUSY = 1,
    DWC_PROF_STATE_SUCCESS = 2,
    DWC_PROF_STATE_ERROR = 3
} DWCProfState;

typedef enum NvramCommand {
    NVRAM_COMMAND_NONE = 0,
    NVRAM_COMMAND_READ = 1,
    NVRAM_COMMAND_WRITE_ENABLE = 2,
    NVRAM_COMMAND_WRITE_PAGE = 3,
    NVRAM_COMMAND_STATUS_ENABLED = 4,
    NVRAM_COMMAND_STATUS_DONE = 5,
    NVRAM_COMMAND_RECOVER = 6,
    NVRAM_COMMAND_WRITE_DISABLE = 7
} NvramCommand;

typedef enum DWCBmResult {
    DWC_BM_OK = 0,
    DWC_BM_E_WRITE = -10000,
    DWC_BM_E_READ = -10001,
    DWC_BM_E_AP_LOST = -10002,
    DWC_BM_E_ID_LOST = -10003
} DWCBmResult;

typedef enum DWCFriendDataType {
    DWC_FRIENDDATA_NONE = 0,
    DWC_FRIENDDATA_LOGIN_ID = 1,
    DWC_FRIENDDATA_FRIEND_KEY = 2,
    DWC_FRIENDDATA_GS_PROFILE_ID = 3
} DWCFriendDataType;

struct DWCAuthConsoleInfo {
    /* 000 */ char userid [14];  /* %013llu */
    /* 00e */ char passwd [7];  /* %03u */
    /* 015 */ char gamecd [5];  /* 02fffe0c */
    /* 01a */ char makercd [3];  /* 02fffe10 */
    /* 01d */ char unitcd [2];  /* "0" */
    /* 01f */ char macadr [13];  /* 12 hex digits */
    /* 02c */ char lang [3];  /* %02x, 8 and above becomes 1 */
    /* 02f */ char birth [5];  /* %02x%02x month, day */
    /* 034 */ char devtime [13];  /* yymmddhhmmss */
    /* 041 */ char bssid [13];
    /* 04e */ char ssid [0x21];  /* sent only behind a hotspot login page */
    /* 06f */ char apinfo [15];  /* "%02d:0000000-00": AP type, spot information from +72 */
    /* 07e */ u16 devname[11];  /* owner nickname, UTF-16 */
};

struct DWCAuthGlobal {
    /* 000 */ s32 unk_0;  /* 1 adds iswfc=1; only ever set to 0 in this ROM */
    /* 004 */ DWCAuthWork *work;
    /* 008 */ s32 ingamesnCheckResult;  /* 0 not checked, 1 valid, 2 not allowed; also read as sIngamesnCheckResult_dwc_auth */
};

struct DWCAuthWork {
    /* 000 */ u8 stack[0x1000];
    /* 1000 */ u32 unk_1000;
    /* 1004 */ s32 error;  /* DWCAuthError, under mutex */
    /* 1008 */ DWCAuthResult result;
    /* 11cc */ DWCAuthParam param;
    /* 1214 */ u8 unk_1214[0x100];
    /* 1314 */ DWCHttp *http;  /* given by the caller */
    /* 1318 */ OSThread thread;  /* id at 1384 */
    /* 13d8 */ OSMutex mutex;
    /* 13f0 */ s32 isAborted;
};

struct DWCConntestServer {
    /* 000 */ s32 unk_0;
    /* 004 */ const char *url;
};

struct DWCHttpParam {
    /* 000 */ const char *url;
    /* 004 */ s32 method;  /* DWCHttpMethod */
    /* 008 */ s32 bufSize;  /* first size of the reply buffer (0x200, 0x400, 0x1000) */
    /* 00c */ DWCAllocFn alloc;
    /* 010 */ DWCFreeFn free;
    /* 014 */ s32 isTestServer;  /* 1 when the URL is not the release URL; only copied to sIsTestServer_dwc_http */
    /* 018 */ s32 timeout;  /* ms without received data */
};

struct DWCHttpBuffer {
    /* 000 */ char *start;
    /* 004 */ char *cur;  /* write position */
    /* 008 */ char *end;
    /* 00c */ u32 size;
};

struct DWCHttpEntry {
    /* 000 */ char *key;
    /* 004 */ char *value;
};

struct DWCHttp {
    /* 000 */ u8 stack[0x1000];  /* stack of the HTTP thread */
    /* 1000 */ u8 isCreated;  /* 0xff after a successful create */
    /* 1001 */ u8 pad_1001[3];
    /* 1004 */ DWCHttpParam param;
    /* 1020 */ s32 result;  /* DWCHttpResult */
    /* 1024 */ char url [0x100];  /* copy, cut into parts */
    /* 1124 */ char *host;
    /* 1128 */ char *path;  /* without the first slash, NULL if none */
    /* 112c */ u32 serverAddr;  /* resolved address (in 020723d4 called sock) */
    /* 1130 */ s32 useSsl;  /* 1 for https */
    /* 1134 */ u16 port;  /* 80, 443 or from the URL */
    /* 1136 */ u16 pad_1136;
    /* 1138 */ struct { u8 pad_0[0xc]; CPSSslConnection *ssl; u8 pad_10[0x38]; u32 recvBufSize; void *recvBuf; u32 unk_50; u32 sendBufSize; void *sendBuf; u8 pad_5c[0x44]; } socket;
    /* 11d8 */ CPSSslConnection ssl;
    /* 1a08 */ void *recvBuf;  /* 0xb68 bytes */
    /* 1a0c */ void *sendBuf;  /* 0x5ea bytes */
    /* 1a10 */ u32 randomSeed[8];  /* OS_GetLowEntropyData, passed to CPS_SslAddRandomSeed */
    /* 1a30 */ s32 postItemCount;  /* 0: next item is written without & */
    /* 1a34 */ DWCHttpBuffer request;
    /* 1a44 */ DWCHttpBuffer reply;  /* header and body as received */
    /* 1a54 */ OSMutex lengthMutex;  /* guards the next two */
    /* 1a6c */ s32 contentLength;  /* 1 unknown */
    /* 1a70 */ s32 receivedLength;  /* body bytes, -1 before the end of the header */
    /* 1a74 */ DWCHttpEntry results[32];
    /* 1b74 */ OSThread thread;  /* id at 1be0 */
    /* 1c34 */ OSMutex abortMutex;
    /* 1c4c */ s32 isAborted;
};

struct DWCHttpEntryList {
    /* 000 */ DWCHttpEntry *entries;
    /* 004 */ s32 max;  /* 32 */
    /* 008 */ s32 count;
};

struct DWCNetcheckGlobal {
    /* 000 */ DWCHttp *http;
    /* 004 */ DWCNetcheckWork *work;
    /* 008 */ u32 unk_8;
    /* 00c */ u32 conntestAddr;  /* server address of the test page; written only */
    /* 010 */ s32 mode;  /* 1: hotspot errors count as success; no writer in this ROM */
    /* 014 */ s32 isHotspotRedirected;  /* gIsHotspotRedirected_dwc_netcheck, read by dwc_auth.c and dwc_prof.c */
    /* 018 */ u8 unk_18[0x18];
    /* 030 */ DWCHttpParam httpParam;  /* sHttpParam_dwc_netcheck */
    /* 04c */ DWCAuthParam authParam;  /* sAuthParam_dwc_netcheck */
};

struct DWCNetcheckWork {
    /* 000 */ u8 stack[0x1000];
    /* 1000 */ s32 error;  /* under mutex */
    /* 1004 */ s32 returnCode;
    /* 1008 */ u8 unk_1008[0x100];
    /* 1108 */ DWCNetcheckParam param;
    /* 1114 */ char *redirectReply;  /* whole reply 302 of the test page, sent as HTML */
    /* 1118 */ char *hotspotReply;  /* whole reply to the login, sent as HotSpotResponse on failure */
    /* 111c */ OSThread thread;  /* id at 1188 */
    /* 11dc */ OSMutex mutex;
};

struct DWCNvramGlobal {
    /* 000 */ vu16 result;  /* 0 ok, ff error */
    /* 002 */ u8 pad_2[2];
    /* 004 */ vu32 isDone;  /* set by Callback_NVRAM */
    /* 008 */ u32 address;  /* settings area = u16 at NVRAM 20h * 8 - 400h */
    /* 00c */ u8 wifi[14];  /* sWiFi_dwc_backup */
};

struct DWCProfWork {
    /* 000 */ DWCHttp http;
    /* 1c50 */ s32 isHttpCreated;
    /* 1c54 */ char url [0x101];  /* NAS URL with /ac replaced by /pr */
    /* 1d55 */ u8 pad_1d55[3];
    /* 1d58 */ s8 *results;  /* one byte per word */
    /* 1d5c */ s32 *badWordCount;
    /* 1d60 */ s32 wordCount;
};

struct W60Obj_02072094 {
    u8 pad0[0x1000];
    u8 f1000;                 /* 0x1000 */
    u8 pad1001[3];
    DWCHttpParam cfg;      /* 0x1004 */
    s32 res;                  /* 0x1020 */
    u8 pad1024[0x1a08 - 0x1024];
    void *buf1;               /* 0x1a08 */
    void *buf2;               /* 0x1a0c */
    u8 pad1a10[0x1a44 - 0x1a10];
    u8 f1a44[0x28];           /* 0x1a44 */
    s32 f1a6c;                /* 0x1a6c */
    s32 f1a70;                /* 0x1a70 */
    u8 pad1a74[0x1c50 - 0x1a74];
};

struct UnkStruct_02072cf4 {
    u8 pad[0x1a74];
    DWCHttpEntry tab[0x20];
};

struct UnkCtx_02072b2c {
    u8 pad0[0x1a44];
    char *buf;
    u8 pad1a48[0x2c];
    u8 entries[0x100];
};

struct W60Http_02072980 {
    u8 pad0[0x1024];
    char url[0x100];      /* 0x1024 */
    char *host;           /* 0x1124 */
    char *path;           /* 0x1128 */
    u32 f112c;
    s32 ssl;              /* 0x1130 */
    u16 port;             /* 0x1134 */
};

struct UnkSsl_020723d4 {
    u8 pad0[0x800];
    u32 f800;
    u8 pad804[0xc];
    void *cb;
    u8 pad814[0x1c];
};

struct UnkSub_020723d4 {
    u8 pad0[0xc];
    UnkSsl_020723d4 *ssl;
    u8 pad10[0x90];
    UnkSsl_020723d4 sslBody;
};

struct UnkCtx_020723d4 {
    u8 pad0[0x101c];
    s32 timeout;
    s32 state;
    u8 pad1024[0x100];
    u32 f1124;
    u32 f1128;
    s32 sock;
    s32 useSsl;
    u16 port;
    u16 pad1136;
    UnkSub_020723d4 sub;
    u8 pad1a08[0x2c];
    char *req;
    u8 pad1a38[0xc];
    DWCHttpBuffer buf;
    u8 mutex[0x18];
    s32 total;
    s32 recvd;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char kRootCaList_dwc_http[];
extern char data_0210c378[];
extern char data_0210c384[];
extern char data_0210c38c[];
extern char data_0210c394[];
extern char data_0210c398[];
extern char data_0210c3a8[];
extern char data_0210c3bc[];
extern char data_0210c3c0[];
extern char data_0210c414[];
extern char data_0210c434[];
extern char data_0210c440[];
extern char data_0210c444[];
extern char data_0210c44c[];
extern char data_0210c450[];
extern char data_0210c458[];
extern char data_0210c464[];
extern char data_0210c468[];
extern char data_0210c46c[];
extern char data_0210c470[];
extern char data_0210c47c[];
extern char data_0210c480[];
extern char data_0210c484[];
extern char data_0210c488[];
extern u32 sIsTestServer_dwc_http;
extern u32 CPSMyIp;

s32 DWC_Http_Create(W60Obj_02072094 *o, DWCHttpParam *cfg);
BOOL DWC_Http_FinishHeader(u8 *o);
void DWC_Http_StartThread(u8 *o, u32 prio);
void DWC_Http_Abort(u8 *o);
s32 DWCi_Http_CheckAbort(s32 p0);
void DWCi_Http_InitSocket(u8 *o);
void DWCi_Http_ResolveHost(s32 p0);
BOOL DWCi_Http_ParseLength(u8 *o);
void DWCi_Http_Thread(UnkCtx_020723d4 *p);
void DWC_Http_Destroy(u8 *o);
s32 DWCi_Http_WriteRequestLine(u8 *o);
BOOL DWC_Http_Add_HeaderItem(u8 *o, const char *key, const char *val);
BOOL DWC_Http_Add_PostBase64Item(u8 *o, const char *name, u64 v);
BOOL DWC_Http_Add_PostText(u8 *o, const char *s);
s32 DWCi_Http_CertCallback(s32 p0);
s32 DWCi_Http_AllocBuffer(s32 p0, u8 *p1, s32 p2);
void DWCi_Http_FreeBuffer(s32 p0, u8 *p1);
BOOL DWCi_Http_GrowBuffer(u8 *o, DWCHttpBuffer *b, s32 n);
BOOL DWCi_Http_ParseUrl(W60Http_02072980 *o, const char *url);
BOOL DWCi_Http_AddResultEntry(u8 *o, DWCHttpEntryList *l, const char *key, const char *val);
BOOL DWC_Http_ParseResult(UnkCtx_02072b2c *ctx, s32 mode);
void *DWC_Http_GetResultItem(UnkStruct_02072cf4 *o, const char *name);
s32 DWC_Http_GetBase64ResultItem(s32 p0, s32 p1, s32 p2, s32 p3);
s32 DWC_Http_CopyResultItem(s32 p0, s32 p1, s32 p2, s32 p3);
void DWCi_Http_FreeResultEntries(u8 *o, DWCHttpEntry *tab, s32 n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AUTH_DWC_HTTP_H */
