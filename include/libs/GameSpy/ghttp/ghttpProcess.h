#ifndef LIBS_GAMESPY_GHTTP_GHTTPPROCESS_H
#define LIBS_GAMESPY_GHTTP_GHTTPPROCESS_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/ghttp/ghttpBuffer.h"
#include "libs/GameSpy/ghttp/ghttpMain.h"
#include "libs/GameSpy/ghttp/types.h"
#include "libs/GameSpy/gp/gpiCallback.h"

typedef struct GHIBuffer GHIBuffer;
typedef struct GHIConnection GHIConnection;
typedef struct GHIEncryptor GHIEncryptor;
typedef struct GHIPost GHIPost;
typedef struct GHIPostData GHIPostData;
typedef struct GHIPostState GHIPostState;
typedef struct GHIPostingState GHIPostingState;
typedef struct GPGetReverseBuddiesResponseArg GPGetReverseBuddiesResponseArg;
typedef struct GSISockAddrIn GSISockAddrIn;
typedef struct NumStr_020a2b38 NumStr_020a2b38;
typedef struct UnkStruct_020a2974 UnkStruct_020a2974;
typedef struct W66SockAddrIn W66SockAddrIn;
typedef struct gsSSLCipherSuiteDesc gsSSLCipherSuiteDesc;
typedef struct gsSSLClientHelloMsg gsSSLClientHelloMsg;

#define GHTTP_DEFAULT_PORT        80
#define GHTTPS_DEFAULT_PORT       443
#define GHI_MAX_REDIRECTS         10
#define GHI_CHUNK_HEADER_SIZE     10
#define GHI_CONNECTIONS_INCREMENT 4
#define GHI_MAX_ENCRYPT_FRAGMENT  0x3f01     /* most bytes put into one SSL record */
#define GHI_MULTIPART_BOUNDARY    "Qr4G823s23d---<<><><<<>--7d118e0536"
#define GP_DONE 0x601                       /* GPProfileSearchResponseArg.more */
#define GPI_BM_MESSAGE 1                    /* message type sent by gpSendBuddyMessageA */
#define GPI_NUM_CALLBACKS 9                 /* gpSetCallback; DWC sets 0 error, 1 buddy request, 2 buddy status, 3 buddy message, 7 buddy auth */

typedef enum GHTTPState {
    GHTTPSocketInit = 0,
    GHTTPHostLookup = 1,
    GHTTPLookupPending = 2,
    GHTTPConnecting = 3,
    GHTTPSecuringSession = 4,
    GHTTPSendingRequest = 5,
    GHTTPPosting = 6,
    GHTTPWaiting = 7,
    GHTTPReceivingStatus = 8,
    GHTTPReceivingHeaders = 9,
    GHTTPReceivingFile = 10
} GHTTPState;

typedef enum GHTTPResult {
    GHTTPSuccess = 0,
    GHTTPOutOfMemory = 1,
    GHTTPBufferOverflow = 2,
    GHTTPParseURLFailed = 3,
    GHTTPHostLookupFailed = 4,
    GHTTPSocketFailed = 5,
    GHTTPConnectFailed = 6,
    GHTTPBadResponse = 7,
    GHTTPRequestRejected = 8,
    GHTTPUnauthorized = 9,
    GHTTPForbidden = 10,
    GHTTPFileNotFound = 11,
    GHTTPServerError = 12,
    GHTTPFileWriteFailed = 13,
    GHTTPFileReadFailed = 14,
    GHTTPFileIncomplete = 15,
    GHTTPFileToBig = 16,
    GHTTPEncryptionError = 17,
    GHTTPRequestCancelled = 18
} GHTTPResult;

typedef enum GHIRequestType {
    GHIGET = 0,
    GHISAVE = 1,
    GHISTREAM = 2,
    GHIHEAD = 3,
    GHIPOST = 4
} GHIRequestType;

typedef enum GHIProtocol {
    GHIHttp = 0,
    GHIHttps = 1
} GHIProtocol;

typedef enum GHIRecvResult {
    GHIRecvData = 0,
    GHINoData = 1,
    GHIConnClosed = 2,
    GHIError = 3
} GHIRecvResult;

typedef enum GHITrySendResult {
    GHITrySendError = 0,
    GHITrySendSent = 1,
    GHITrySendBuffered = 2
} GHITrySendResult;

typedef enum GHIPostingResult {
    GHIPostingError = 0,
    GHIPostingDone = 1,
    GHIPostingPosting = 2,
    GHIPostingWaitForContinue = 3
} GHIPostingResult;

typedef enum GHIChunkState {
    CRHeader = 0,
    CRChunk = 1,
    CRFooter = 2,
    CRFinal = 3
} GHIChunkState;

typedef enum GHIEncryptionResult {
    GHIEncryptionResult_None = 0,
    GHIEncryptionResult_Success = 1,
    GHIEncryptionResult_BufferTooSmall = 2,
    GHIEncryptionResult_Error = 3
} GHIEncryptionResult;

typedef s32 GHTTPByteCount;

typedef s32 GHTTPRequest;

typedef void (*ghttpPostCallback)(GHTTPRequest request, GHTTPByteCount bytesPosted, GHTTPByteCount totalBytes,
                                  s32 objectsPosted, s32 totalObjects, void *param);

struct GHIPostingState {
    /* 000 */ DArray states;  /* 0x00 of GHIPostState */
    /* 004 */ s32 index;  /* part being sent */
    /* 008 */ GHTTPByteCount bytesPosted;
    /* 00c */ GHTTPByteCount totalBytes;  /* Content-Length */
    /* 010 */ ghttpPostCallback callback;
    /* 014 */ void *param;  /* written only */
    /* 018 */ GHTTPBool waitPostContinue;
    /* 01c */ GHTTPBool completed;  /* body sent; a later request on the connection becomes a GET */
};

typedef void (*ghttpProgressCallback)(GHTTPRequest request, GHTTPState state, const char *buffer, GHTTPByteCount bufferLen,
                                      GHTTPByteCount bytesReceived, GHTTPByteCount totalSize, void *param);

typedef GHTTPBool (*ghttpCompletedCallback)(GHTTPRequest request, GHTTPResult result, char *buffer, GHTTPByteCount bufferLen,
                                            void *param);

struct GHIConnection {
    /* 000 */ GHTTPBool inUse;
    /* 004 */ GHTTPRequest request;  /* index in the table */
    /* 008 */ s32 uniqueID;
    /* 00c */ GHIRequestType type;
    /* 010 */ GHTTPState state;
    /* 014 */ char *URL;
    /* 018 */ char *serverAddress;
    /* 01c */ u32 serverIP;  /* 0x01c -1 = not resolved, 0 = pending */
    /* 020 */ u16 serverPort;  /* host order */
    /* 022 */ u8 pad_22[2];
    /* 024 */ char *requestPath;
    /* 028 */ GHIProtocol protocol;
    /* 02c */ char *sendHeaders;  /* extra header lines of the user */
    /* 030 */ s32 unk_30;  /* set to 0 (SDK: FILE of a save request) */
    /* 034 */ GHTTPBool blocking;
    /* 038 */ GHTTPBool persistConnection;  /* Connection: Keep-Alive instead of close */
    /* 03c */ GHTTPResult result;
    /* 040 */ ghttpProgressCallback progressCallback;
    /* 044 */ ghttpCompletedCallback completedCallback;
    /* 048 */ void *callbackParam;
    /* 04c */ s32 socket;  /* 0x04c -1 = none */
    /* 050 */ s32 socketError;
    /* 054 */ GHIBuffer sendBuffer;  /* start 800h, step 1000h */
    /* 078 */ GHIBuffer encodeBuffer;  /* plain text collected before encryption; 800h, 400h */
    /* 09c */ GHIBuffer recvBuffer;  /* plain received data, status line and headers; 800h, 800h */
    /* 0c0 */ GHIBuffer decodeBuffer;  /* received data still encrypted; 800h, 400h */
    /* 0e4 */ GHIBuffer getFileBuffer;  /* file of a GET; the user's buffer or 800h, 800h */
    /* 108 */ GHTTPBool userBufferSupplied;
    /* 10c */ s32 statusMajorVersion;
    /* 110 */ s32 statusMinorVersion;
    /* 114 */ s32 statusCode;
    /* 118 */ s32 statusStringIndex;  /* in recvBuffer */
    /* 11c */ s32 headerStringIndex;  /* in recvBuffer */
    /* 120 */ GHTTPBool completed;  /* done or failed; result says which */
    /* 124 */ GHTTPByteCount fileBytesReceived;
    /* 128 */ GHTTPByteCount totalSize;  /* Content-Length, -1 = unknown */
    /* 12c */ char *redirectURL;  /* set by a 3xx answer, taken by ghiRedirectConnection */
    /* 130 */ s32 redirectCount;
    /* 134 */ GHTTPBool chunkedTransfer;
    /* 138 */ char chunkHeader [GHI_CHUNK_HEADER_SIZE + 1];  /* hex size line */
    /* 143 */ u8 pad_143[1];
    /* 144 */ s32 chunkHeaderLen;
    /* 148 */ s32 chunkBytesLeft;
    /* 14c */ GHIChunkState chunkReadingState;
    /* 150 */ GHTTPBool processing;  /* guard against re-entry from a callback */
    /* 154 */ GHTTPBool connectionClosed;
    /* 158 */ GHTTPBool throttle;
    /* 15c */ u32 lastThrottleRecv;  /* ms */
    /* 160 */ GHIPost *post;
    /* 164 */ GHIPostingState postingState;
    /* 184 */ u32 maxRecvTime;  /* ms per call of ghiDoReceivingFile, default 500 */
    /* 188 */ char *proxyOverrideServer;
    /* 18c */ u16 proxyOverridePort;  /* default 80 */
    /* 18e */ u8 pad_18e[2];
    /* 190 */ GHIEncryptor encryptor;
    /* 1b0 */ void *handle;  /* resolver thread handle (gsiStartResolvingHostnameThread) */
};

struct GHIPost {
    /* 000 */ DArray data;  /* 0x00 of GHIPostData */
    /* 004 */ ghttpPostCallback callback;  /* copied to the posting state */
    /* 008 */ void *param;  /* copied to the posting state, but the callback gets connection->callbackParam */
    /* 00c */ GHTTPBool hasFiles;  /* multipart/form-data */
    /* 010 */ GHTTPBool hasSoap;  /* text/xml; also waits for 100 Continue */
    /* 014 */ GHTTPBool useDIME;  /* application/dime, parts padded to 4 bytes */
    /* 018 */ GHTTPBool autoFree;  /* free with the request */
};

struct GHIPostState {
    /* 000 */ GHIPostData *data;
    /* 004 */ s32 pos;  /* 0x04 bytes sent of this part, -1 = part header not sent yet */
    /* 008 */ void *file;  /* FILE * of a disk file */
    /* 00c */ s32 len;  /* length of a disk file */
};

struct GPGetReverseBuddiesResponseArg {
    /* 000 */ GPResult result;
    /* 004 */ s32 numProfiles;
    /* 008 */ void *profiles;
};

struct GSISockAddrIn {
    /* 000 */ u8 sin_len;
    /* 001 */ u8 sin_family;  /* 2 = AF_INET */
    /* 002 */ u16 sin_port;  /* network order */
    /* 004 */ u32 sin_addr;
};

struct gsSSLCipherSuiteDesc {
    /* 000 */ s32 suiteID;  /* 4 = RSA with RC4-128 and MD5 */
    /* 004 */ s32 unk_4;  /* 16 */
    /* 008 */ s32 unk_8;  /* 16 */
    /* 00c */ s32 unk_c;  /* 0 */
};

struct gsSSLClientHelloMsg {
    /* 000 */ u8 contentType;  /* 16h handshake */
    /* 001 */ u8 versionMajor;  /* 3 */
    /* 002 */ u8 versionMinor;  /* 0 */
    /* 003 */ u8 lengthNBO[2];  /* 2dh */
    /* 005 */ u8 handshakeType;  /* 1 */
    /* 006 */ u8 handshakeLengthNBO[3];  /* 29h */
    /* 009 */ u8 clientVersionMajor;  /* 3 */
    /* 00a */ u8 clientVersionMinor;  /* 0 */
    /* 00b */ u8 time[4];
    /* 00f */ u8 random[28];
    /* 02b */ u8 sessionIdLen;  /* 0 */
    /* 02c */ u16 cipherSuitesLengthNBO;  /* 2 */
    /* 02e */ u16 cipherSuiteNBO;  /* 4 */
    /* 030 */ u8 compressionMethodsLen;  /* 1 */
    /* 031 */ u8 compressionMethod;  /* 0 */
};

struct W66SockAddrIn {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
};

struct NumStr_020a2b38 {
    char s[11];
};

struct UnkStruct_020a2974 {
    u8 pad0[0x3c];
    s32 err;            /* 0x03c */
    u8 pad40[0x120 - 0x40];
    s32 done;           /* 0x120 */
    u8 pad124[0x134 - 0x124];
    s32 chunked;        /* 0x134 */
    u8 line[0xc];       /* 0x138 */
    s32 lineLen;        /* 0x144 */
    s32 remain;         /* 0x148 */
    s32 state;          /* 0x14c */
};

#ifdef __cplusplus
extern "C" {
#endif

extern NumStr_020a2b38 data_020fdfc8;
extern char data_0210fc18[];
extern char data_0210fc20[];
extern char data_0210fc2c[];
extern char data_0210fc30[];
extern char data_0210fc34[];
extern char data_0210fc4c[];
extern char data_0210fc94[];
extern char data_0210fcd4[];
extern char data_0210fce4[];
extern char data_0210fcfc[];
extern char data_0210fd18[];
extern char data_0210fd30[];
extern char data_0210fd3c[];
extern const char data_0210fd50[];
extern const char data_0210fd64[];
extern const char data_0210fd6c[];
extern const char data_0210fd74[];
extern const char data_0210fd7c[];
extern const char data_0210fd88[];
extern const char data_0210fd90[];
extern char data_0210fd98[];
extern const char data_0210fd9c[];
extern const char data_0210fda8[];
extern const char data_0210fdb8[];
extern const char data_0210fdc4[];
extern const char data_0210fdd0[];
extern const char data_0210fdd8[];
extern const char data_0210fddc[];
extern const char data_0210fdec[];
extern char data_0210fdfc[];
extern char data_0210fe08[];
extern char data_0210fe14[];
extern char data_0210fe24[];
extern char data_0210fe38[];
extern char data_0210fe4c[];
extern const char data_0210fe50[];
extern const char data_0210fe60[];
extern const char data_0210fe78[];
extern const char data_0210fe90[];
extern const char data_0210fea4[];
extern char data_0210fec0[];
extern char data_0210fed4[];
extern char data_0210fed8[];
extern char data_0210fee0[];
extern char data_0210feec[];
extern char data_0210fefc[];
extern char data_0210ff0c[];
extern char data_0210ff28[];
extern u16 ghiProxyPort;

BOOL ghiParseURL(GHIConnection *u);
void ghiDoSocketInit(GHIConnection *c);
void ghiDoHostLookup(GHIConnection *c);
void ghiDoLookupPending(GHIConnection *c);
void ghiDoConnecting(GHIConnection *c);
void ghiDoSecuringSession(GHIConnection *c);
void ghiDoSendingRequest(GHIConnection *c);
void ghiDoPosting(GHIConnection *c);
void ghiDoWaiting(GHIConnection *c);
BOOL ghiParseStatus(GHIConnection *c);
void ghiDoReceivingStatus(GHIConnection *c);
BOOL ghiDeliverIncomingFileData(GHIConnection *c, char *data, s32 len);
int ghiParseChunkSize(u8 *p);
void ghiAppendToChunkHeaderBuffer(s32 p0, s32 p1, s32 p2);
BOOL ghiProcessIncomingFileData(UnkStruct_020a2974 *c, const char *data, s32 len);
void ghiDoReceivingHeaders(GHIConnection *c);
void ghiDoReceivingFile(GHIConnection *c);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GHTTP_GHTTPPROCESS_H */
