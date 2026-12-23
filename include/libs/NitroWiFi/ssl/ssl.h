#ifndef LIBS_NITROWIFI_SSL_SSL_H
#define LIBS_NITROWIFI_SSL_SSL_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroWiFi/ssl/ssl_md5.h"
#include "libs/NitroWiFi/ssl/rca4.h"
#include "libs/NitroWiFi/ssl/ssl_sha1.h"

typedef struct CPSCaInfo CPSCaInfo;
typedef struct CPSMd5Ctx CPSMd5Ctx;
typedef struct CPSRc4Ctx CPSRc4Ctx;
typedef struct CPSRsaPrivateKey CPSRsaPrivateKey;
typedef struct CPSSha1Ctx CPSSha1Ctx;
typedef struct CPSSoc CPSSoc;
typedef struct CPSSslConnection CPSSslConnection;
typedef struct CPSSslSession CPSSslSession;
typedef struct UnkHash_020bd98c UnkHash_020bd98c;
typedef struct UnkSsl_020bd7e4 UnkSsl_020bd7e4;
typedef struct UnkStruct_020bcaf8 UnkStruct_020bcaf8;
typedef struct UnkStruct_020bcc2c UnkStruct_020bcc2c;
typedef struct UnkStruct_020bcf6c UnkStruct_020bcf6c;
typedef struct UnkStruct_020bd1b0 UnkStruct_020bd1b0;
typedef struct UnkStruct_020bd98c UnkStruct_020bd98c;
typedef struct UnkStruct_020bda1c UnkStruct_020bda1c;
typedef struct UnkStruct_020bdab0 UnkStruct_020bdab0;
typedef struct UnkStruct_020bdb7c UnkStruct_020bdb7c;
typedef struct UnkStruct_020bdd04 UnkStruct_020bdd04;
typedef struct UnkStruct_020bdf28 UnkStruct_020bdf28;
typedef struct W41DnsQuery W41DnsQuery;
typedef struct W41Ssl W41Ssl;

#define SSL_RECORD_MAX   0x4805 /* record with header; larger is an error */
#define SSL_WRITE_MAX    0xb4f  /* application data per written record */
#define SSL_SESSION_NUM  4

typedef enum CPSSslState {
    SSL_STATE_START = 0,
    SSL_STATE_CLIENT_HELLO = 1,
    SSL_STATE_SERVER_HELLO = 2,
    SSL_STATE_CERTIFICATE = 3,
    SSL_STATE_SERVER_HELLO_DONE = 4,
    SSL_STATE_CLIENT_KEY_EXCHANGE = 5,
    SSL_STATE_FINISHED = 6,
    SSL_STATE_CHANGE_CIPHER_SPEC = 7,
    SSL_STATE_CONNECTED = 8,
    SSL_STATE_ERROR = 9
} CPSSslState;

typedef enum CPSSslCipher {
    SSL_RSA_WITH_RC4_128_MD5 = 4,
    SSL_RSA_WITH_RC4_128_SHA = 5
} CPSSslCipher;

typedef enum CPSSslCertResult {
    CERT_OK = 0,
    CERT_NO_ROOT_CA = 1,
    CERT_BAD_SIGNATURE = 2,
    CERT_UNKNOWN_SIGNATURE_ALG = 3,
    CERT_UNKNOWN_KEY_ALG = 4,
    CERT_WRONG_HOST = 16384,
    CERT_OUT_OF_DATE = 32768
} CPSSslCertResult;

typedef enum SslContentType {
    SSL_CONTENT_CHANGE_CIPHER_SPEC = 20,
    SSL_CONTENT_ALERT = 21,
    SSL_CONTENT_HANDSHAKE = 22,
    SSL_CONTENT_APPLICATION_DATA = 23
} SslContentType;

typedef enum SslHandshakeType {
    SSL_HS_CLIENT_HELLO = 1,
    SSL_HS_SERVER_HELLO = 2,
    SSL_HS_CERTIFICATE = 11,
    SSL_HS_CERTIFICATE_REQUEST = 13,
    SSL_HS_SERVER_HELLO_DONE = 14,
    SSL_HS_CLIENT_KEY_EXCHANGE = 16,
    SSL_HS_FINISHED = 20
} SslHandshakeType;

struct CPSCaInfo {
    /* 000 */ const char *name;  /* distinguished name, parts joined with ", " */
    /* 004 */ s32 modulusLength;  /* bytes: 0x80 or 0x100 in the ROM */
    /* 008 */ const u8 *modulus;  /* big endian */
    /* 00c */ s32 exponentLength;
    /* 010 */ const u8 *exponent;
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

struct CPSSslSession {
    /* 000 */ u8 sessionId[0x20];
    /* 020 */ u8 masterSecret[0x30];
    /* 050 */ u32 time;  /* OS_GetTick() >> 16 (1/8 s); expires after 0x3bd (120 s) */
    /* 054 */ u32 ip;  /* 0 for sessions accepted as a server */
    /* 058 */ u16 port;
    /* 05a */ u8 isValid;
    /* 05b */ u8 pad_5b;
};

struct W41Ssl {
    u8 master[0x30];            /* 0x000 */
    u8 has_sess;                /* 0x030 */
    u8 resumed;                 /* 0x031 */
    u16 cipher;                 /* 0x032 */
    u8 pad34[0x20];
    u8 srand[0x20];             /* 0x054 */
    u8 sessid[0x20];            /* 0x074 */
    u8 pad94[0x348 - 0x94];
    u8 sha[0x3fc - 0x348];      /* 0x348 */
    u8 md5[0x455 - 0x3fc];      /* 0x3fc */
    u8 state;                   /* 0x455 */
    u8 pad456[2];
    s32 certtype;               /* 0x458 */
    s32 certidx;                /* 0x45c */
    u8 *certstart;              /* 0x460 */
    u8 *certend;                /* 0x464 */
    u8 digest[0x14];            /* 0x468 */
    u32 digestlen;              /* 0x47c */
    u8 pad480[0x5af - 0x480];
    u8 noverify;                /* 0x5af */
    char name[0x814 - 0x5b0];   /* 0x5b0 */
    void **arr;                 /* 0x814 */
    s32 n;                      /* 0x818 */
};

struct W41DnsQuery {
    u8 data[0x30];  /* 0x00 */
    u8 found;       /* 0x30 */
    u8 pad31[0x43];
    char name[0x20]; /* 0x74 */
};

struct UnkStruct_020bcc2c {
    u8 pad0[0x458];
    u32 sigalg;        /* 0x458 */
    u32 keyalg;        /* 0x45c */
    u8 *tbs;           /* 0x460 */
    u8 *tbsend;        /* 0x464 */
    u8 pad468[0x484 - 0x468];
    u32 modlen2;       /* 0x484 */
    u8 *mod2;          /* 0x488 */
    u32 explen2;       /* 0x48c */
    u8 *exp2;          /* 0x490 */
    u8 mod[0x100];     /* 0x494 */
    u32 modlen;        /* 0x594 */
    u8 exp[8];         /* 0x598 */
    u32 explen;        /* 0x5a0 */
    u8 *sig;           /* 0x5a4 */
    u32 siglen;        /* 0x5a8 */
    u8 subj;           /* 0x5ac */
    u8 key;            /* 0x5ad */
    u8 attr;           /* 0x5ae */
    u8 valid;          /* 0x5af */
    char issuer[0x100];  /* 0x5b0 */
    char subject[0x100]; /* 0x6b0 */
    char cn[0x50];       /* 0x7b0 */
    u8 pad800[0xc];
    u32 now;             /* 0x80c */
};

struct UnkSsl_020bd7e4 {
    u8 master[0x30];
    u16 f30;
    u16 cipher;
    u8 crand[0x20];
    u8 srand[0x20];
    u8 keys[0x48];
    u8 *wmac;
    u8 *wkey;
    u8 padc4[4];
    u8 wrc4[0x1d4 - 0xc8];
    u8 *rmac;
    u8 *rkey;
    u8 pad1dc[4];
    u8 rrc4[0x348 - 0x1e0];
    u8 sha[0x3fc - 0x348];
    u8 md5[0x454 - 0x3fc];
    u8 side;
};

struct UnkHash_020bd98c {
    u8 md5[0xb0];
    u8 side;
};

struct UnkStruct_020bd98c {
    u8 secret[0x3a4];
    UnkHash_020bd98c h;
};

struct UnkStruct_020bda1c {
    u8 secret[0x2ec];
    u8 sha[0x168];
    u8 side;
};

struct UnkStruct_020bcaf8 {
    u8 pad[0x814];
    CPSCaInfo **arr; /* 0x814 */
    s32 n;                      /* 0x818 */
};

struct UnkStruct_020bdd04 {
    u8 pad0[0x32];
    u16 cipher;                 /* 0x032 */
    u8 pad34[0xbc - 0x34];
    u8 *macsecret;              /* 0x0bc */
    u8 padc0[8];
    u8 rc4[0x1cc - 0xc8];       /* 0x0c8 */
    u8 seq[8];                  /* 0x1cc */
    u8 seq2[8];                 /* 0x1d4 */
    u8 pad1dc[0x348 - 0x1dc];
    u8 sha[0x3fc - 0x348];      /* 0x348 */
    u8 md5[0x455 - 0x3fc];      /* 0x3fc */
};

struct UnkStruct_020bdb7c {
    u8 pad0[0x32];
    u16 cipher;                 /* 0x032 */
    u8 pad34[0x1d4 - 0x34];
    u8 *macsecret;              /* 0x1d4 */
    u8 pad1d8[0x2e4 - 0x1d8];
    u8 seq[8];                  /* 0x2e4 */
    u8 seq2[8];                 /* 0x2ec */
    u8 pad2f4[0x348 - 0x2f4];
    u8 sha[0x3fc - 0x348];      /* 0x348 */
    u8 md5[0x455 - 0x3fc];      /* 0x3fc */
    u8 state;                   /* 0x455 */
};

struct UnkStruct_020bdf28 {
    u8 pad0[0x1d4];
    void *rkey;                 /* 0x1d4 */
    u8 pad1d8[0x2e4 - 0x1d8];
    u8 rseq[8];                 /* 0x2e4 */
    u8 pad2ec[0x454 - 0x2ec];
    u8 server;                  /* 0x454 */
    u8 state;                   /* 0x455 */
    u8 appdata;                 /* 0x456 */
    u8 pad457[0x5ac - 0x457];
    u8 certreq;                 /* 0x5ac */
    u8 pad5ad[0x824 - 0x5ad];
    u8 *rec;                    /* 0x824 */
    u32 reclen;                 /* 0x828 */
    u32 recoff;                 /* 0x82c */
};

struct UnkStruct_020bd1b0 {
    u8 pad0[0x455];
    u8 state;          /* 0x455 */
    u8 pad456[2];
    s32 certtype;      /* 0x458 */
    s32 certidx;       /* 0x45c */
    u8 pad460[0x480 - 0x460];
    u8 key[0x594 - 0x480]; /* 0x480 */
    u32 modlen;        /* 0x594 */
    u8 pad598[8];
    u32 explen;        /* 0x5a0 */
    u8 pad5a4[8];
    u8 subj;           /* 0x5ac */
    u8 haskey;         /* 0x5ad */
    u8 attr;           /* 0x5ae */
    u8 valid;          /* 0x5af */
    char issuer[0x100];  /* 0x5b0 */
    char subject[0x100]; /* 0x6b0 */
    char cn[0x50];       /* 0x7b0 */
    u32 host;            /* 0x800 */
    u8 *certp;           /* 0x804 */
    u32 certlen;         /* 0x808 */
    u32 now;             /* 0x80c */
    u32 (*cb)(u32 r, struct UnkStruct_020bd1b0 *s, s32 i); /* 0x810 */
};

struct UnkStruct_020bdab0 {
    u8 secret[0x2ec];
    u8 sha[0x5c];
    u8 shaBak[0x5c];
    u8 md5[0x58];
    u8 md5Bak[0x58];
    u8 side;
    u8 state;
};

struct UnkStruct_020bcf6c {
    u8 pad0[0x468];
    u8 digest[0x14];  /* 0x468 */
    u32 digestlen;    /* 0x47c */
    u8 pad480[0x5a4 - 0x480];
    u8 *sig;          /* 0x5a4 */
    s32 siglen;       /* 0x5a8 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sNoCertificateAlert_ssl[];
extern u8 pairlist[];
extern char data_021137c0[];
extern char data_021137c4[];
extern char data_021137c8[];
extern char data_021137cc[];
extern char data_021137d4[];

void find_session_from_id(W41DnsQuery *q);
void find_session_from_IP(W41DnsQuery *q, u32 ip, u16 port);
void cache_session(W41DnsQuery *q, u32 ip, u16 port);
void purge_session(W41DnsQuery *q);
u32 date2sec(void);
s32 CPS_GetSslHandshakePriority(void);
void CPS_SetSslHandshakePriority(s32 p0);
s32 enter_computebound(void);
void exit_computebound(s32 p0);
void CPS_SetRootCa(s32 p0, s32 p1);
CPSCaInfo *get_rootCA(UnkStruct_020bcaf8 *o, const char *name);
s32 cert_item_len(u8 **pp);
void make_dn(char *dst, const char *src, s32 n);
u32 parse_time(u8 *s, s32 type);
s32 cert_item(UnkStruct_020bcc2c *c, u8 **pp, s32 depth, s32 idx, s32 mode);
s32 validate_signature(UnkStruct_020bcf6c *ssl, CPSCaInfo *k);
u32 auth_cert(W41Ssl *s);
s32 chars_till_end(const s8 *s);
BOOL compare_fqdn(const char *s, const char *pat);
void rcv_certificate(UnkStruct_020bd1b0 *s, u8 *p);
void rcv_server_hello(W41Ssl *s, u8 *m);
BOOL has_method(u8 *p, s32 n, s32 w, u32 id);
u16 select_method(u8 *p, s32 n, s32 w);
s32 version_ok(s32 p0);
void client_hello_v2(u8 *ctx, u8 *p);
void client_hello(u8 *ctx, u8 *p);
void decrypt_premaster_secret(u8 *out, const u8 *in, CPSRsaPrivateKey *k);
void create_ms_sub(void *out, const char *label, u8 *ctx);
void create_master_secret(u8 *ctx);
void create_key_block(UnkSsl_020bd7e4 *c);
void rcv_client_key_exchange(s32 p0, s32 p1);
void finished_md5(UnkStruct_020bd98c *ctx, u8 *out, u8 flag);
void finished_sha1(UnkStruct_020bda1c *ctx, u8 *out, u8 flag);
void rcv_finished(UnkStruct_020bdab0 *ctx, u8 *mac);
void add1_be8(u8 *end);
s32 decrypt(s32 p0, s32 p1, s32 p2);
s32 make_plaintext(UnkStruct_020bdb7c *s, u8 *rec);
s32 make_ciphertext(UnkStruct_020bdd04 *s, u8 *rec);
s32 tcp_read_raw_nbytes(u8 *dst, s32 len, void *s);
void update_digest(s32 p0, s32 p1, s32 p2);
void parse_record_in_buf(UnkStruct_020bdf28 *s, u8 *rec);
u8 parse_record(CPSSoc *c);
void set_random(u8 *out, s32 len);
void CPS_SslAddRandomSeed(const void *data, u32 n);
void send_change_cipher_spec_and_finished(CPSSoc *c);
void send_client_hello(CPSSoc *c);
void send_client_key_exchange(CPSSoc *c);
s32 mustget_change_cipher_spec_and_finished(s32 p0);
s32 ssl_connect_try(CPSSoc *c);
s32 CPSi_SslConnect(u8 *p0);
u8 *CPSi_SslRead(s32 *outLen, CPSSoc *c);
void CPSi_SslConsume(s32 p0, u8 *p1);
void try_fill_record(CPSSoc *c);
s32 CPSi_SslGetLength(CPSSoc *c);
s32 CPSi_SslWrite2(const u8 *src1, u32 len1, const u8 *src2, u32 len2, CPSSoc *c);
void CPSi_SslShutdown(CPSSoc *c);
void CPSi_SslClose(u8 *p0);
void CPS_SetSsl(s32 p0);
void CPSi_SslPeriodical(s32 now);
void CPSi_SslCleanup(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SSL_SSL_H */
