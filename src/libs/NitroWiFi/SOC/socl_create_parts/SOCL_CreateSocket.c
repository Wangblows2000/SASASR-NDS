#include <nitro/types.h>
#include "base.h"

typedef struct CPContext CPContext;
typedef struct CPSCaInfo CPSCaInfo;
typedef struct CPSMd5Ctx CPSMd5Ctx;
typedef struct CPSRc4Ctx CPSRc4Ctx;
typedef struct CPSRsaPrivateKey CPSRsaPrivateKey;
typedef struct CPSSackBlock CPSSackBlock;
typedef struct CPSSha1Ctx CPSSha1Ctx;
typedef struct CPSSoc CPSSoc;
typedef struct CPSSslConnection CPSSslConnection;
typedef struct OSAlarm OSAlarm;
typedef struct OSContext OSContext;
typedef struct OSMessageQueue OSMessageQueue;
typedef struct OSMutex OSMutex;
typedef struct OSMutexLink OSMutexLink;
typedef struct OSMutexQueue OSMutexQueue;
typedef struct OSThread OSThread;
typedef struct OSThreadLink OSThreadLink;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct SOCLBuffer SOCLBuffer;
typedef struct SOCLCommandPipe SOCLCommandPipe;
typedef struct SOCLRecvPipe SOCLRecvPipe;
typedef struct SOCLSendPipe SOCLSendPipe;
typedef struct SOCLSocket SOCLSocket;
typedef struct SOCLUdpPacket SOCLUdpPacket;
typedef struct UnkStruct_020b7110_cnt UnkStruct_020b7110_cnt;
typedef struct UnkStruct_021136cc_SOCL_CreateSocket UnkStruct_021136cc_SOCL_CreateSocket;

typedef enum OSThreadState {
    OS_THREAD_STATE_WAITING = 0,
    OS_THREAD_STATE_READY = 1,
    OS_THREAD_STATE_TERMINATED = 2
} OSThreadState;

struct OSThreadQueue {
    /* 000 */ OSThread *head;  /* 4 */
    /* 004 */ OSThread *tail;
};

struct CPContext {
    /* 000 */ u64 div_numer;
    /* 008 */ u64 div_denom;
    /* 010 */ u64 sqrt;
    /* 018 */ u16 div_mode;
    /* 01a */ u16 sqrt_mode;
};

struct OSContext {
    /* 000 */ u32 cpsr;  /* 1f, or 3f for a thumb entry; OSi_ExitThread_ArgSpecified sets 80 (IRQ off) */
    /* 004 */ u32 r[13];  /* r0..r12; r[0] = thread argument */
    /* 038 */ u32 sp;
    /* 03c */ u32 lr;  /* OS_ExitThread for a new thread */
    /* 040 */ u32 pc_plus4;
    /* 044 */ u32 sp_svc;
    /* 048 */ CPContext cp_context;
};

struct OSThreadLink {
    /* 000 */ OSThread *prev;  /* 4 */
    /* 004 */ OSThread *next;
};

struct OSMutexQueue {
    /* 000 */ OSMutex *head;  /* 4 */
    /* 004 */ OSMutex *tail;
};

typedef void (*OSThreadDestructor)(void *arg);

struct OSThread {
    /* 000 */ OSContext context;
    /* 064 */ OSThreadState state;  /* u32; the ITCM IRQ code reads it as u16 */
    /* 068 */ OSThread *next;  /* list of all threads, sorted by priority */
    /* 06c */ u32 id;
    /* 070 */ u32 priority;  /* smaller = runs first */
    /* 074 */ void *profiler;  /* set to 0 only */
    /* 078 */ OSThreadQueue *queue;  /* queue it sleeps in */
    /* 07c */ OSThreadLink link;  /* links in that queue: prev 7c, next 80 */
    /* 084 */ OSMutex *mutex;  /* mutex it waits for in OS_LockMutex */
    /* 088 */ OSMutexQueue mutexQueue;  /* mutexes it owns */
    /* 090 */ u32 stackTop;  /* lowest address */
    /* 094 */ u32 stackBottom;  /* highest address */
    /* 098 */ u32 stackWarningOffset;  /* set to 0 only */
    /* 09c */ OSThreadQueue joinQueue;  /* threads in OS_JoinThread */
    /* 0a4 */ void *specific[3];  /* [0] is the CPSSoc of the NitroWiFi stack (seg49) */
    /* 0b0 */ OSAlarm *alarmForSleep;  /* alarm of OS_Sleep */
    /* 0b4 */ OSThreadDestructor destructor;
    /* 0b8 */ void *userParameter;  /* not used here */
    /* 0bc */ u32 systemErrno;  /* not used here */
};

struct CPSCaInfo {
    /* 000 */ const char *name;  /* distinguished name, parts joined with ", " */
    /* 004 */ s32 modulusLength;  /* bytes: 0x80 or 0x100 in the ROM */
    /* 008 */ const u8 *modulus;  /* big endian */
    /* 00c */ s32 exponentLength;
    /* 010 */ const u8 *exponent;
};

struct CPSMd5Ctx {
    /* 000 */ u32 state[4];
    /* 010 */ u32 count[2];  /* length in bits, low word first */
    /* 018 */ u8 buffer[0x40];
};

struct CPSRc4Ctx {
    /* 000 */ u8 i;
    /* 001 */ u8 j;
    /* 002 */ u8 s[0x100];
};

struct CPSRsaPrivateKey {
    /* 000 */ s32 modulusLength;
    /* 004 */ const u8 *modulus;
    /* 008 */ s32 primePLength;
    /* 00c */ const u8 *primeP;
    /* 010 */ s32 primeQLength;
    /* 014 */ const u8 *primeQ;
    /* 018 */ s32 exponentPLength;  /* d mod (p - 1) */
    /* 01c */ const u8 *exponentP;
    /* 020 */ s32 exponentQLength;  /* d mod (q - 1) */
    /* 024 */ const u8 *exponentQ;
    /* 028 */ s32 coefficientLength;  /* q^-1 mod p */
    /* 02c */ const u8 *coefficient;
};

struct CPSSackBlock {
    /* 000 */ u32 start;  /* 0 = entry not used */
    /* 004 */ u32 length;
    /* 008 */ u32 age;  /* higher is newer; order of the blocks in the SACK option */
};

struct CPSSha1Ctx {
    /* 000 */ u32 state[5];
    /* 014 */ u32 count[2];  /* length in bits, HIGH word first */
    /* 01c */ u8 buffer[0x40];
};

struct SOCLBuffer {
    /* 000 */ s32 size;
    /* 004 */ u8 *ptr;
};

typedef BOOL (*CPSUdpCallback)(void *data, u32 length, CPSSoc *soc);

struct CPSSoc {
    /* 000 */ OSThread *owner;  /* set by CPS_SocUse, NULL = not in use */
    /* 004 */ s32 waitReason;  /* CPSSocWait */
    /* 008 */ u8 state;  /* CPSSocState */
    /* 009 */ u8 isSsl;  /* set by CPS_SetSsl (seg50) */
    /* 00a */ u16 localPort;  /* for a ping socket: sequence number of the last request */
    /* 00c */ CPSSslConnection *ssl;
    /* 010 */ u32 stateTime;  /* OS tick >> 16 at the start of SYN_SENT / SYN_RCVD */
    /* 014 */ u32 localIp;  /* destination address of the received SYN or UDP packet */
    /* 018 */ u16 remotePort;  /* 0 = any */
    /* 01a */ u16 boundRemotePort;  /* value of CPS_SocBind, restored when a half-open connection expires */
    /* 01c */ u32 remoteIp;  /* 0 = any, 0xffffffff = broadcast */
    /* 020 */ u32 boundRemoteIp;  /* value of CPS_SocBind, restored like boundRemotePort */
    /* 024 */ u32 recvNext;  /* next sequence number expected from the peer */
    /* 028 */ u32 recvAcked;  /* recvNext as sent in the last segment */
    /* 02c */ u32 ackTime;  /* low word of the OS tick at the last segment with ACK */
    /* 030 */ u16 advertisedWindow;  /* window sent in the last segment */
    /* 032 */ u8 delayedAckCount;  /* ACKs held back since the last segment; the second one is sent */
    /* 033 */ u8 isSackPermitted;  /* peer sent TCP option 4 */
    /* 034 */ u32 sendNext;  /* own sequence number of the next segment */
    /* 038 */ u16 peerWindow;
    /* 03a */ u16 peerMss;  /* TCP option 2, 0x218 when absent */
    /* 03c */ u32 sendAcked;  /* highest acknowledge number of the peer */
    /* 040 */ u32 ackSegments;  /* ACK segments received since the write began, limits the send burst */
    /* 044 */ CPSUdpCallback udpCallback;
    /* 048 */ u32 recvBufferSize;
    /* 04c */ u8 *recvBuffer;
    /* 050 */ u32 recvLength;  /* bytes in recvBuffer */
    /* 054 */ u32 sendBufferSize;  /* set by the owner (020b856c, scavenger: 0x180) */
    /* 058 */ u8 *sendBuffer;  /* headers are built here, transport header at +0x22 */
    /* 05c */ u32 unk_5c;  /* buffer pair filled by SOCL in seg48, not used here */
    /* 060 */ u32 unk_60;
    /* 064 */ u32 lingerBufferSize;  /* set by SOCL (020b72a0), not read here */
    /* 068 */ u8 *lingerBuffer;  /* data kept for the next CPS_SocWrite or CPS_SocFlush */
    /* 06c */ u32 lingerLength;
    /* 070 */ CPSSackBlock sack[4];
};

typedef u32 (*CPSSslAuthCallback)(u32 result, struct CPSSslConnection *ssl, s32 depth);

struct CPSSslConnection {
    /* 000 */ u8 masterSecret[0x30];  /* premaster secret first, then master secret */
    /* 030 */ u8 hasSession;  /* sessionId is valid, offer or cache it */
    /* 031 */ u8 isResumed;  /* server accepted the offered session */
    /* 032 */ u16 cipherSuite;  /* CPSSslCipher; 0 = none in common */
    /* 034 */ u8 clientRandom[0x20];  /* first 4 bytes: seconds since 1970, big endian */
    /* 054 */ u8 serverRandom[0x20];
    /* 074 */ union { u8 sessionId[0x20]; u8 keyBlock[0x48]; };
    /* 0bc */ u8 *writeMacSecret;  /* the next pointers point into keyBlock */
    /* 0c0 */ u8 *writeKey;
    /* 0c4 */ u32 unk_c4;  /* not accessed here; place of an IV pointer */
    /* 0c8 */ CPSRc4Ctx writeCipher;
    /* 1ca */ u8 pad_1ca[2];
    /* 1cc */ u8 writeSequence[8];  /* big endian record counter, in the MAC */
    /* 1d4 */ u8 *readMacSecret;  /* NULL until a key block exists */
    /* 1d8 */ u8 *readKey;
    /* 1dc */ u32 unk_1dc;  /* not accessed here; place of an IV pointer */
    /* 1e0 */ CPSRc4Ctx readCipher;
    /* 2e2 */ u8 pad_2e2[2];
    /* 2e4 */ u8 readSequence[8];
    /* 2ec */ CPSSha1Ctx handshakeSha1;  /* running hash of all handshake messages */
    /* 348 */ CPSSha1Ctx sha1;  /* work context, also backup while finished is computed */
    /* 3a4 */ CPSMd5Ctx handshakeMd5;
    /* 3fc */ CPSMd5Ctx md5;  /* work context, also backup */
    /* 454 */ u8 isServer;  /* always 0 in this ROM */
    /* 455 */ u8 state;  /* CPSSslState */
    /* 456 */ u8 hasAppData;  /* record holds decrypted application data */
    /* 457 */ u8 pad_457;
    /* 458 */ s32 signatureAlgorithm;  /* certificate being parsed index in object[]: 3 md5WithRSA, 4 sha1WithRSA, -1 none */
    /* 45c */ s32 keyAlgorithm;  /* index in object[]: 1 rsaEncryption, 2 rsa, -1 none */
    /* 460 */ u8 *signedStart;  /* the part of the certificate covered by the signature */
    /* 464 */ u8 *signedEnd;
    /* 468 */ u8 certDigest[0x14];
    /* 47c */ u32 certDigestLength;  /* 0x10 or 0x14 */
    /* 480 */ CPSCaInfo nextKey;  /* key of the next certificate of the chain; name not set */
    /* 494 */ u8 modulus[0x100];  /* public key of the server certificate */
    /* 594 */ s32 modulusLength;  /* at least 0x33 */
    /* 598 */ u8 exponent[8];
    /* 5a0 */ s32 exponentLength;
    /* 5a4 */ u8 *signature;
    /* 5a8 */ s32 signatureLength;
    /* 5ac */ union { u8 isSubject; u8 isCertRequested; };
    /* 5ad */ u8 keyPending;  /* nonzero: the next bit string and integers are the RSA key */
    /* 5ae */ u8 lastAttribute;  /* 5: the next string is the common name */
    /* 5af */ u8 isDateValid;  /* today is inside the validity period */
    /* 5b0 */ char issuer [0x100];
    /* 6b0 */ char subject [0x100];
    /* 7b0 */ char commonName [0x50];
    /* 800 */ const char *hostName;  /* expected server name; NULL: no check */
    /* 804 */ u8 *certificate;  /* DER of the current certificate */
    /* 808 */ u32 certificateLength;
    /* 80c */ u32 today;  /* year << 16 | month << 8 | day */
    /* 810 */ CPSSslAuthCallback authCallback;  /* gets CPSSslCertResult, returns 0 to accept */
    /* 814 */ CPSCaInfo **rootCa;
    /* 818 */ s32 rootCaCount;
    /* 81c */ CPSRsaPrivateKey *privateKey;  /* server side */
    /* 820 */ u32 unk_820;
    /* 824 */ u8 *record;  /* CPSiAlloc buffer of the current record */
    /* 828 */ u32 recordLength;  /* with the 5-byte header */
    /* 82c */ u32 recordOffset;  /* bytes received, or read position in application data */
};

struct OSMutexLink {
    /* 000 */ OSMutex *next;  /* 4 */
    /* 004 */ OSMutex *prev;
};

struct OSMutex {
    /* 000 */ OSThreadQueue queue;  /* threads waiting for it */
    /* 008 */ OSThread *thread;  /* owner, 0 = free */
    /* 00c */ u32 count : 24;  /* lock depth */
    /* 00c */ u32 type : 8;  /* OSMutexType >> 24, 0 while free */
    /* 010 */ OSMutexLink link;  /* in OSThread.mutexQueue: next 10, prev 14 */
};

typedef void *OSMessage;

struct OSMessageQueue {
    /* 000 */ OSThreadQueue queueSend;  /* senders waiting for a free place */
    /* 008 */ OSThreadQueue queueReceive;  /* receivers waiting for a message */
    /* 010 */ OSMessage *msgArray;
    /* 014 */ s32 msgCount;  /* size of the array */
    /* 018 */ s32 firstIndex;
    /* 01c */ s32 usedCount;
};

struct SOCLCommandPipe {
    /* 000 */ OSMessageQueue queue;
    /* 020 */ OSThread thread;  /* SOCLi_CommandPacketHandler */
    /* 0e0 */ OSMutex mutex;  /* one reader or writer */
};

struct SOCLRecvPipe {
    /* 000 */ SOCLCommandPipe pipe;
    /* 0f8 */ s32 consumed;  /* bytes copied but not yet given back to CPS */
    /* 0fc */ u16 consumeThreshold;
    /* 0fe */ s8 isPeek;
    /* 0ff */ u8 pad_ff[0x1];
    /* 100 */ SOCLUdpPacket *udpTail;
    /* 104 */ SOCLUdpPacket *udpHead;
    /* 108 */ u16 udpUsed;
    /* 10a */ u16 udpMax;
    /* 10c */ OSThreadQueue udpQueue;
};

struct SOCLSendPipe {
    /* 000 */ SOCLCommandPipe pipe;
    /* 0f8 */ SOCLBuffer ring;
    /* 100 */ u16 writePos;
    /* 102 */ u16 readPos;  /* moved when the write command has ended */
    /* 104 */ OSThreadQueue waitQueue;
    /* 10c */ SOCLSocket *socket;  /* socket whose thread sends */
};

struct SOCLSocket {
    /* 000 */ CPSSoc soc;
    /* 0a0 */ SOCLRecvPipe *rcvPipe;
    /* 0a4 */ SOCLSendPipe *sndPipe;
    /* 0a8 */ s32 lastResult;  /* result of the last command */
    /* 0ac */ volatile s16 flags;  /* SOCL_FLAG_ */
    /* 0ae */ s8 isBlocking;
    /* 0af */ s8 type;  /* SOCLSocketType */
    /* 0b0 */ u16 localPort;
    /* 0b2 */ u16 remotePort;
    /* 0b4 */ u32 remoteIp;
    /* 0b8 */ SOCLSocket *next;
};

struct SOCLUdpPacket {
    /* 000 */ SOCLUdpPacket *next;
    /* 004 */ u16 length;
    /* 006 */ u16 port;
    /* 008 */ u32 addr;
    /* 00c */ u8 data[4];
};

struct UnkStruct_021136cc_SOCL_CreateSocket {
    u8 pad[0x18];
    void *(*alloc)(u32 size);
    void (*free)(void *p);
};

struct UnkStruct_020b7110_cnt {
    int f0;
    int f4;
};

/* allocator table (pointer at SOCLiConfigPtr): alloc at +0x18, free at +0x1c */

extern UnkStruct_021136cc_SOCL_CreateSocket *SOCLiConfigPtr;

#pragma thumb on

extern UnkStruct_020b7110_cnt SOCLiSocketCount;

SOCLSocket *SOCLi_StartupSocket(void *cfg);
void *SOCLi_CreateCommandPacket(void (*cb)(void), void *s, int flags);
void SOCLi_ExecCommandPacketInCtrlPipe(SOCLSocket *s, void *m);
void SOCLi_CreateSocketCallBack(void);

static inline BOOL IsOpen(SOCLSocket *s) {
    BOOL r = FALSE;
    if (s != NULL) {
        if ((s->flags & 1) != 0) {
            r = TRUE;
        } else {
            r = FALSE;
        }
    }
    return r;
}

static inline BOOL IsStream(SOCLSocket *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

int SOCL_CreateSocket(void *cfg) {
    SOCLSocket *s;
    if (SOCLiConfigPtr == NULL) {
        return -39;
    }
    s = SOCLi_StartupSocket(cfg);
    if (s == NULL) {
        return -49;
    }
    SOCLi_ExecCommandPacketInCtrlPipe(s, SOCLi_CreateCommandPacket(SOCLi_CreateSocketCallBack, s, 1));
    if (IsOpen(s) != FALSE) {
        if (IsStream(s) != FALSE) {
            SOCLiSocketCount.f0++;
        } else {
            SOCLiSocketCount.f4++;
        }
    }
    return (int)s;
}

#pragma thumb reset
