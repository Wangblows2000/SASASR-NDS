#include <nitro/types.h>
#include "base.h"

typedef struct DArrayImplementation DArrayImplementation;
typedef struct GHIBuffer GHIBuffer;
typedef struct GHIConnection GHIConnection;
typedef struct GHIEncryptor GHIEncryptor;
typedef struct GHIPost GHIPost;
typedef struct GHIPostingState GHIPostingState;
typedef struct W34GReqTab_ghiNewConnection W34GReqTab_ghiNewConnection;
typedef struct gsCryptRSAKey gsCryptRSAKey;
typedef struct gsLargeInt_t gsLargeInt_t;
typedef struct gsSSL gsSSL;

#define GHI_CHUNK_HEADER_SIZE     10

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

typedef enum GHIChunkState {
    CRHeader = 0,
    CRChunk = 1,
    CRFooter = 2,
    CRFinal = 3
} GHIChunkState;

typedef enum GHTTPEncryptionEngine {
    GHTTPEncryptionEngine_None = 0,
    GHTTPEncryptionEngine_GameSpy = 1
} GHTTPEncryptionEngine;

typedef void (*ArrayElementFreeFn)(void *elem);

struct DArrayImplementation {
    /* 000 */ s32 count;  /* number of elements */
    /* 004 */ s32 capacity;  /* allocated elements */
    /* 008 */ s32 elemsize;  /* 0x08 bytes per element */
    /* 00c */ s32 growby;  /* elements added by ArrayGrow; 0 at creation becomes 8 */
    /* 010 */ ArrayElementFreeFn elemfreefn;  /* called by ArrayFree, ArrayDeleteAt, ArrayReplaceAt; may be NULL */
    /* 014 */ void *list;  /* element data */
};

typedef s32 GHTTPBool;

struct GHIBuffer {
    /* 000 */ GHIConnection *connection;  /* gets completed/result on errors */
    /* 004 */ char *data;
    /* 008 */ s32 size;  /* allocated bytes */
    /* 00c */ s32 len;  /* 0x0c bytes stored */
    /* 010 */ s32 pos;  /* read or send position */
    /* 014 */ s32 sizeIncrement;  /* growth step of ghiResizeBuffer */
    /* 018 */ GHTTPBool fixed;  /* may not grow */
    /* 01c */ GHTTPBool dontFree;  /* data belongs to the caller */
    /* 020 */ GHTTPBool readOnly;  /* append is refused, reset writes no terminator */
};

typedef struct DArrayImplementation *DArray;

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

typedef s32 (*GHIEncryptorInitFunc)(GHIConnection *connection, GHIEncryptor *encryptor);

typedef s32 (*GHIEncryptorCleanupFunc)(GHIConnection *connection, GHIEncryptor *encryptor);

typedef s32 (*GHIEncryptorEncryptFunc)(GHIConnection *connection, GHIEncryptor *encryptor, const char *plain, s32 plainLen,
                                       char *encrypted, s32 *encryptedLen);

typedef s32 (*GHIEncryptorDecryptFunc)(GHIConnection *connection, GHIEncryptor *encryptor, char *encrypted, s32 *encryptedLen,
                                       char *decrypted, s32 *decryptedLen);

struct GHIEncryptor {
    /* 000 */ gsSSL *interface;
    /* 004 */ GHTTPEncryptionEngine engine;  /* 0 = no encryption */
    /* 008 */ GHTTPBool initialized;  /* set by the init function */
    /* 00c */ GHTTPBool sessionEstablished;  /* set by the server's change cipher spec */
    /* 010 */ GHIEncryptorInitFunc initFunc;
    /* 014 */ GHIEncryptorCleanupFunc cleanupFunc;
    /* 018 */ GHIEncryptorEncryptFunc encryptFunc;
    /* 01c */ GHIEncryptorDecryptFunc decryptFunc;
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

struct gsLargeInt_t {
    /* 000 */ u32 mLength;  /* used words */
    /* 004 */ u32 mData[64];  /* lowest word first, 2048 bits */
};

struct gsCryptRSAKey {
    /* 000 */ gsLargeInt_t modulus;
    /* 104 */ gsLargeInt_t exponent;
};

struct gsSSL {
    /* 000 */ s32 sessionLen;  /* not 0 after the server hello */
    /* 004 */ u8 sessionData[0x100];  /* session id from the server hello */
    /* 104 */ u16 cipherSuite;  /* chosen by the server */
    /* 106 */ u8 pad_106[2];
    /* 108 */ gsCryptRSAKey serverPublicKey;  /* from the first certificate */
    /* 310 */ u8 sendSeqNBO[8];  /* send sequence number, big endian */
    /* 318 */ u8 receiveSeqNBO[8];  /* not used by the functions here */
    /* 320 */ u8 clientWriteMACSecret[20];
    /* 334 */ u8 serverWriteMACSecret[20];
    /* 348 */ u8 clientWriteKey[16];
    /* 358 */ u8 serverWriteKey[16];
    /* 368 */ u8 unk_368[0x20];  /* not used here (room for two 16-byte IVs) */
    /* 388 */ s32 clientWriteMACLen;  /* 0x388 = 16 */
    /* 38c */ s32 serverWriteMACLen;  /* 0x38c = 16 */
    /* 390 */ s32 clientWriteKeyLen;  /* 0x390 = 16 */
    /* 394 */ s32 serverWriteKeyLen;  /* 0x394 = 16 */
    /* 398 */ u8 unk_398[8];
    /* 3a0 */ u8 sendRC4[0x102];  /* RC4 state for sent records */
    /* 4a2 */ u8 recvRC4[0x102];  /* RC4 state for received records */
    /* 5a4 */ u8 finishHashMD5[0x58];  /* MD5 context over all handshake messages */
    /* 5fc */ u8 finishHashSHA1[0x68];  /* SHA1 context over all handshake messages */
    /* 664 */ u8 serverRandom[32];  /* from the server hello */
    /* 684 */ u8 clientRandom[32];  /* 4 bytes time (0) and 28 random bytes */
    /* 6a4 */ u8 premasterSecret[48];  /* 3, 0, then random */
    /* 6d4 */ u8 masterSecret[48];
};

struct W34GReqTab_ghiNewConnection {
    s32 count;          /* 0x00 */
    s32 active;         /* 0x04 */
    s32 unk8;           /* 0x08 */
    GHIConnection **reqs;     /* 0x0c */
};

/* sGhiConnectionTable: request table */

extern W34GReqTab_ghiNewConnection sGhiConnectionTable;

void ghiLock(void);
void ghiUnlock(void);

#pragma thumb on

s32 ghiFindFreeSlot(void);
void memset(void *dst, s32 val, u32 size);
BOOL ghiInitBuffer(void *owner, GHIBuffer *b, s32 size, s32 grow);
BOOL ghiFreeConnection(GHIConnection *c);

GHIConnection *ghiNewConnection(void) {
    s32 idx;
    GHIConnection *r;
    BOOL ok;
    ghiLock();
    idx = ghiFindFreeSlot();
    if (idx == -1) {
        ghiUnlock();
        return NULL;
    }
    r = (GHIConnection *)sGhiConnectionTable.reqs[idx];
    memset(r, 0, sizeof(GHIConnection));
    r->inUse = 1;
    r->request = idx;
    r->uniqueID = sGhiConnectionTable.unk8++;
    r->type = 0;
    r->state = 0;
    r->URL = 0;
    r->serverAddress = 0;
    r->serverIP = 0;
    r->serverPort = 0;
    r->requestPath = 0;
    r->sendHeaders = 0;
    r->unk_30 = 0;
    r->blocking = 0;
    r->persistConnection = 0;
    r->result = 0;
    r->progressCallback = 0;
    r->completedCallback = 0;
    r->callbackParam = 0;
    r->socket = -1;
    r->socketError = 0;
    r->userBufferSupplied = 0;
    r->statusMajorVersion = 0;
    r->statusMinorVersion = 0;
    r->statusCode = 0;
    r->statusStringIndex = 0;
    r->headerStringIndex = 0;
    r->completed = 0;
    r->fileBytesReceived = 0;
    r->totalSize = -1;
    r->redirectURL = 0;
    r->redirectCount = 0;
    r->chunkedTransfer = 0;
    r->processing = 0;
    r->throttle = 0;
    r->lastThrottleRecv = 0;
    r->post = 0;
    r->maxRecvTime = 500;
    r->proxyOverridePort = 80;
    r->proxyOverrideServer = 0;
    r->encryptor.interface = 0;
    r->handle = 0;
    ok = ghiInitBuffer(r, &r->sendBuffer, 0x800, 0x1000);
    if (ok) ok = ghiInitBuffer(r, &r->encodeBuffer, 0x800, 0x400);
    if (ok) ok = ghiInitBuffer(r, &r->recvBuffer, 0x800, 0x800);
    if (ok) ok = ghiInitBuffer(r, &r->decodeBuffer, 0x800, 0x400);
    if (!ok) {
        ghiFreeConnection(r);
        ghiUnlock();
        return NULL;
    }
    sGhiConnectionTable.active++;
    ghiUnlock();
    return r;
}

#pragma thumb reset
