#ifndef LIBS_GAMESPY_GHTTP_GHTTPENCRYPTION_H
#define LIBS_GAMESPY_GHTTP_GHTTPENCRYPTION_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/common/gsLargeInt.h"
#include "libs/GameSpy/ghttp/ghttpBuffer.h"

typedef struct GHIBuffer GHIBuffer;
typedef struct GHIConnection GHIConnection;
typedef struct UnkConn_0209fcf4 UnkConn_0209fcf4;
typedef struct UnkHolder_0209fcf4 UnkHolder_0209fcf4;
typedef struct UnkRand_0209fcf4 UnkRand_0209fcf4;
typedef struct UnkSsl_0209fcf4 UnkSsl_0209fcf4;
typedef struct UnkStruct_0209fe90 UnkStruct_0209fe90;
typedef struct UnkStruct_020a0020 UnkStruct_020a0020;
typedef struct UnkStruct_020a01f4 UnkStruct_020a01f4;
typedef struct UnkTime_0209fcf4 UnkTime_0209fcf4;
typedef struct W96Ssl W96Ssl;
typedef struct gsCryptRSAKey gsCryptRSAKey;
typedef struct gsLargeInt_t gsLargeInt_t;
typedef struct gsSSL gsSSL;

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

struct UnkStruct_020a01f4 {
    gsSSL *ssl;
};

struct W96Ssl {
    u8 pad0[0x310];
    u8 seqA[8];         /* 0x310 */
    u8 seqB[8];         /* 0x318 */
    u8 macA[20];        /* 0x320 */
    u8 macB[20];        /* 0x334 */
    u8 keyA[16];        /* 0x348 */
    u8 keyB[16];        /* 0x358 */
    u8 pad368[0x388 - 0x368];
    s32 macLenA;        /* 0x388 */
    s32 macLenB;        /* 0x38c */
    s32 keyLenA;        /* 0x390 */
    s32 keyLenB;        /* 0x394 */
    u8 pad398[8];
    u8 rc4A[0x102];     /* 0x3a0 */
    u8 rc4B[0x102];     /* 0x4a2 */
    u8 pad5A4[0x664 - 0x5a4];
    u8 rndA[32];        /* 0x664 */
    u8 rndB[32];        /* 0x684 */
    u8 pre[48];         /* 0x6a4 */
    u8 master[48];      /* 0x6d4 */
};

struct UnkStruct_020a0020 {
    W96Ssl *ssl;        /* 0x00 */
};

struct UnkStruct_0209fe90 {
    gsSSL *ssl;        /* 0x00 */
    u8 pad4[8];
    s32 active;         /* 0x0c */
};

struct UnkTime_0209fcf4 {
    u8 b[4];
};

struct UnkRand_0209fcf4 {
    u8 b[28];
};

struct UnkSsl_0209fcf4 {
    u8 pad0[0x5a4];
    u8 md5[0x58];           /* 0x5a4 */
    u8 sha1[0x68];          /* 0x5fc */
    u8 rndA[32];            /* 0x664 */
    UnkTime_0209fcf4 time;  /* 0x684 */
    UnkRand_0209fcf4 rnd;   /* 0x688 */
    u8 pre[48];             /* 0x6a4 */
    u8 master[48];          /* 0x6d4 */
};

struct UnkHolder_0209fcf4 {
    UnkSsl_0209fcf4 *ssl;   /* 0x00 */
    s32 unk4;               /* 0x04 */
    s32 unk8;               /* 0x08 */
    s32 unkC;               /* 0x0c */
};

struct UnkConn_0209fcf4 {
    u8 pad0[0x54];
    GHIBuffer send;           /* 0x54 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern const u8 kRsaEncryptionOid[];
extern u32 kSslCipherSuites;
extern char data_0210f78c[];
extern const char data_0210f798[];
extern const char data_0210f79c[];
extern const char data_0210f7a0[];
extern const char data_0210f7a4[];
extern const char data_0210f7ac[];
extern char data_0210f7cc[];
extern char data_0210f80c[];
extern u8 data_0210f830[];
extern const u8 data_0210f854[];
extern const u8 data_0210f888[];
extern const u8 data_0210f88c[];
extern const char data_0210f8c0[];
extern const char data_0210f8e4[];
extern const char data_0210f910[];
extern const char data_0210f938[];
extern const char data_0210f958[];
extern const char data_0210f960[];
extern const char data_0210f98c[];

BOOL ghttpSetRequestEncryptionEngine(s32 id, s32 mode);
void ghiEncryptorWriteNBOLength(void *dst, u32 v, u32 n);
BOOL ghiEncryptorReadNBOLength(GHIBuffer *b, u32 *out, u32 n);
BOOL ghiEncryptorParseASN1Sequence(GHIBuffer *b, s32 *out);
void ghiEncryptorGenerateEncryptionKeys(gsSSL *s);
s32 ghiEncryptorSslInitFunc(UnkConn_0209fcf4 *c, UnkHolder_0209fcf4 *h);
s32 ghiEncryptorSslCleanupFunc(s32 p0, u8 *p1);
s32 ghiEncryptorSslEncryptFunc(void *unused, UnkStruct_0209fe90 *conn, const u8 *data, s32 len, u8 *out, s32 *outLen);
s32 ghiEncryptorSslDecryptFunc(GHIConnection *ctx, UnkStruct_020a0020 *conn, u8 *in, s32 *inLen, u8 *out, s32 *outLen);
s32 ghiCertificateChainIsValid(void);
s32 ghiEncryptorProcessSSLHandshake(GHIConnection *ctx, UnkStruct_020a01f4 *conn, GHIBuffer *b);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GHTTP_GHTTPENCRYPTION_H */
