#include <nitro/types.h>
#include "libs/GameSpy/ghttp/ghttpEncryption.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/GameSpy/common/gsCrypt.h"
#include "libs/GameSpy/common/gsLargeInt.h"
#include "libs/GameSpy/common/gsRC4.h"
#include "libs/GameSpy/common/gsSHA1.h"
#include "libs/GameSpy/common/md5c.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/ghttp/ghttpBuffer.h"
#include "libs/GameSpy/ghttp/ghttpConnection.h"
#include "libs/GameSpy/ghttp/ghttpProcess.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"

typedef struct UnkHello_0209fcf4 UnkHello_0209fcf4;
typedef struct UnkReq_0209f7a0 UnkReq_0209f7a0;

struct UnkHello_0209fcf4 {
    u8 type;                /* 0x00 */
    u8 verMaj;              /* 0x01 */
    u8 verMin;              /* 0x02 */
    u8 len[2];              /* 0x03 */
    u8 hsType;              /* 0x05 */
    u8 hsLen[3];            /* 0x06 */
    u8 cverMaj;             /* 0x09 */
    u8 cverMin;             /* 0x0a */
    UnkTime_0209fcf4 time;  /* 0x0b */
    UnkRand_0209fcf4 rnd;   /* 0x0f */
    u8 sidLen;              /* 0x2b */
    u16 csLen;              /* 0x2c */
    u16 cs;                 /* 0x2e */
    u8 compLen;             /* 0x30 */
    u8 comp;                /* 0x31 */
};

struct UnkReq_0209f7a0 {
    u8 pad0[0x14];
    char *url;              /* 0x14 */
    u8 pad18[0x190 - 0x18];
    s32 unk190;             /* 0x190 */
    s32 mode;               /* 0x194 */
    s32 unk198;             /* 0x198 */
    s32 unk19C;             /* 0x19c */
    void *fn1A0;            /* 0x1a0 */
    void *fn1A4;            /* 0x1a4 */
    void *fn1A8;            /* 0x1a8 */
    void *fn1AC;            /* 0x1ac */
};

#pragma thumb on

BOOL ghttpSetRequestEncryptionEngine(s32 id, s32 mode) {
    UnkReq_0209f7a0 *r = (UnkReq_0209f7a0 *)ghiRequestToConnection(id);
    if (r == 0) {
        return FALSE;
    }
    if (r->mode == mode) {
        return TRUE;
    }
    if (r->unk190 != 0 && r->mode != mode) {
        return FALSE;
    }
    if (mode == 0 && strncmp(r->url, data_0210f78c, 8) == 0) {
        return FALSE;
    }
    r->mode = mode;
    if (mode == 0) {
        r->unk190 = 0;
        return TRUE;
    }
    r->unk190 = 0;
    r->fn1A0 = ghiEncryptorSslInitFunc;
    r->fn1A4 = ghiEncryptorSslCleanupFunc;
    r->fn1A8 = ghiEncryptorSslEncryptFunc;
    r->fn1AC = ghiEncryptorSslDecryptFunc;
    r->unk198 = 0;
    r->unk19C = 0;
    return TRUE;
}

void ghiEncryptorWriteNBOLength(void *dst, u32 v, u32 n) {
    u32 be = (u8)(v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v << 24) & 0xff000000);
    u8 *p = (u8 *)&be;
    if (n <= 4) {
        memcpy(dst, p + (4 - n), n);
    }
}

BOOL ghiEncryptorReadNBOLength(GHIBuffer *b, u32 *out, u32 n) {
    u32 v;
    if (n > 4) {
        return FALSE;
    }
    if (!ghiReadDataFromBufferFixed(b, (u8 *)out + (4 - n), n)) {
        return FALSE;
    }
    v = *out;
    *out = (u8)(v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v << 24) & 0xff000000);
    return TRUE;
}

BOOL ghiEncryptorParseASN1Sequence(GHIBuffer *b, s32 *out) {
    s32 len;
    char c = 0;
    if (!ghiReadDataFromBufferFixed(b, &c, 1)) {
        return FALSE;
    }
    if (c != 0x30) {
        return FALSE;
    }
    if (!ghiReadDataFromBufferFixed(b, &c, 1)) {
        return FALSE;
    }
    if ((c & 0x80) == 0x80) {
        len = 0;
        c ^= (char)0x80;
        if (!ghiEncryptorReadNBOLength(b, (u32 *)&len, c)) {
            return FALSE;
        }
        if (len > b->len - b->pos) {
            return FALSE;
        }
        *out = len;
        return TRUE;
    }
    if (c > b->len - b->pos) {
        return FALSE;
    }
    *out = c;
    return TRUE;
}

/* The SHA-1 calls return a status: declared void, CW shares the constants differently. */

static inline void Derive(GSSHA1Context *sha, MD5_CTX *md5, u8 *dig, u8 *out, const char *label, u32 n, u8 *secret, u8 *r1, u8 *r2) {
    GSSHA1Reset((u8 *)sha);
    GSSHA1Input(sha, label, n);
    GSSHA1Input(sha, secret, 48);
    GSSHA1Input(sha, r1, 32);
    GSSHA1Input(sha, r2, 32);
    GSSHA1Result(sha, dig);
    MD5Init((u8 *)md5);
    MD5Update(md5, secret, 48);
    MD5Update(md5, dig, 20);
    MD5Final(out, md5);
}

void ghiEncryptorGenerateEncryptionKeys(gsSSL *s) {
    GSSHA1Context sha;
    MD5_CTX md5;
    u8 dig[20];
    u8 k3[16];
    u8 k2[16];
    u8 k1[16];
    u8 k0[16];
    Derive(&sha, &md5, dig, s->masterSecret, data_0210f798, 1, s->premasterSecret, s->clientRandom, s->serverRandom);
    Derive(&sha, &md5, dig, s->masterSecret + 16, data_0210f79c, 2, s->premasterSecret, s->clientRandom, s->serverRandom);
    Derive(&sha, &md5, dig, s->masterSecret + 32, data_0210f7a0, 3, s->premasterSecret, s->clientRandom, s->serverRandom);
    Derive(&sha, &md5, dig, k0, data_0210f798, 1, s->masterSecret, s->serverRandom, s->clientRandom);
    Derive(&sha, &md5, dig, k1, data_0210f79c, 2, s->masterSecret, s->serverRandom, s->clientRandom);
    Derive(&sha, &md5, dig, k2, data_0210f7a0, 3, s->masterSecret, s->serverRandom, s->clientRandom);
    Derive(&sha, &md5, dig, k3, data_0210f7a4, 4, s->masterSecret, s->serverRandom, s->clientRandom);

    __memcpy(s->clientWriteMACSecret, k0, 16);
    __memcpy(s->serverWriteMACSecret, k1, 16);
    __memcpy(s->clientWriteKey, k2, 16);
    __memcpy(s->serverWriteKey, k3, 16);
    s->clientWriteMACLen = 16;
    s->serverWriteMACLen = 16;
    s->clientWriteKeyLen = 16;
    s->serverWriteKeyLen = 16;
    RC4Init((RC4Context *)s->sendRC4, s->clientWriteKey, s->clientWriteKeyLen);
    RC4Init((RC4Context *)s->recvRC4, s->serverWriteKey, s->serverWriteKeyLen);
    gsDebugFormat(8, 4, 15, data_0210f7ac);
}

s32 ghiEncryptorSslInitFunc(UnkConn_0209fcf4 *c, UnkHolder_0209fcf4 *h) {
    s32 i;
    UnkSsl_0209fcf4 *ssl;
    UnkHello_0209fcf4 rec;
    u16 v;
    if ((u32)(c->send.size - c->send.len) < 0x32) {
        return 2;
    }
    h->ssl = ((void * (*)(u32))gsimalloc)(0x704);
    if (h->ssl == NULL) {
        gsDebugFormat(8, 2, 2, data_0210f7cc, 0x704);
        return 3;
    }
    ((void (*)(void *, s32, u32))memset)(h->ssl, 0, 0x704);
    ssl = h->ssl;
    h->unk8 = 1;
    h->unkC = 0;
    MD5Init(ssl->md5);
    GSSHA1Reset(ssl->sha1);
    rec.type = 0x16;
    rec.verMaj = 3;
    rec.verMin = 0;
    ghiEncryptorWriteNBOLength(rec.len, 0x2d, 2);
    rec.hsType = 1;
    rec.cverMaj = 3;
    rec.cverMin = 0;
    ghiEncryptorWriteNBOLength(rec.hsLen, 0x29, 3);
    ghiEncryptorWriteNBOLength(&rec.time, 0, 4);
    Util_RandSeed(current_time());
    for (i = 0; i < 28; i++) {
        rec.rnd.b[i] = Util_RandInt(0, 0xff);
    }
    __memcpy(&ssl->time, &rec.time, 4);
    __memcpy(&ssl->rnd, &rec.rnd, 28);
    rec.sidLen = 0;
    rec.csLen = 0x200;
    v = kSslCipherSuites;
    rec.cs = (u8)(v >> 8) | ((v << 8) & 0xff00);
    rec.comp = 0;
    rec.compLen = 1;
    MD5Update((MD5_CTX *)ssl->md5, (u8 *)&rec + 5, 0x2d);
    GSSHA1Input((GSSHA1Context *)ssl->sha1, (u8 *)&rec + 5, 0x2d);
    if (!ghiAppendDataToBuffer(&c->send, (const char *)&rec, 0x32)) {
        return 2;
    }
    gsDebugFormat(8, 4, 0xf, data_0210f80c);
    return 1;
}

s32 ghiEncryptorSslCleanupFunc(s32 p0, u8 *p1) {
    if ((s32)p1 != 0) {
        s32 t0 = *(u32 *)p1;
        if (t0 != 0) {
            gsifree(t0);
            *(u32 *)p1 = 0;
        }
        *(u32 *)((u8 *)p1 + 0x8) = 0;
        *(u32 *)((u8 *)p1 + 0xc) = 0;
    }
    gsDebugFormat(8, 4, 0xf, data_0210f830);
    return 1;
}

#pragma thumb reset

/* SSL session state (record layer keys, RC4 states) */

#pragma thumb on

s32 ghiEncryptorSslEncryptFunc(void *unused, UnkStruct_0209fe90 *conn, const u8 *data, s32 len, u8 *out, s32 *outLen) {
    MD5_CTX md5;
    u8 tmp[20];
    u16 hl;
    s32 i;
    gsSSL *s;
    s32 pos;
    s32 mlen = 16;

    if (conn == NULL) {
        goto done;
    }
    s = conn->ssl;
    if (s == NULL || conn->active == 0) {
        if (len > *outLen) {
            return 2;
        }
        memcpy(out, data, len);
        *outLen = *outLen + len;
        goto done;
    }
    hl = (u16)len;
    pos = 0;
    *(u16 *)tmp = ((hl >> 8) & 0xff) | ((hl << 8) & 0xff00);
    if (*outLen < len + 5) {
        return 2;
    }
    out[0] = 0x17;
    out[1] = 3;
    pos += 5;
    out[2] = 0;
    MD5Init((u8 *)&md5);
    MD5Update(&md5, s->clientWriteMACSecret, s->clientWriteMACLen);
    MD5Update(&md5, data_0210f854, 0x30);
    MD5Update(&md5, s->sendSeqNBO, 8);
    MD5Update(&md5, data_0210f888, 1);
    MD5Update(&md5, tmp, 2);
    MD5Update(&md5, data, len);
    MD5Final(tmp + 2, &md5);
    MD5Init((u8 *)&md5);
    MD5Update(&md5, s->clientWriteMACSecret, s->clientWriteMACLen);
    MD5Update(&md5, data_0210f88c, 0x30);
    MD5Update(&md5, tmp + 2, 16);
    MD5Final(tmp + 2, &md5);
    RC4Encrypt((RC4Context *)s->sendRC4, data, out + pos, len);
    pos += len;
    RC4Encrypt((RC4Context *)s->sendRC4, tmp + 2, out + pos, mlen);
    ghiEncryptorWriteNBOLength(out + 3, (u32)(pos + 16) - 5, 2);
    pos += mlen;
    *outLen = *outLen - pos;
    i = 7;
    while (i >= 0) {
        if (s->sendSeqNBO[i] == 0xff) {
            s->sendSeqNBO[i] = 0;
            i--;
        } else {
            s->sendSeqNBO[i]++;
            i = 0;
        }
    }
done:
    return 1;
}

#pragma thumb reset

/* SSL session state (record layer keys, RC4 states) */

#pragma thumb on

s32 ghiEncryptorSslDecryptFunc(GHIConnection *ctx, UnkStruct_020a0020 *conn, u8 *in, s32 *inLen, u8 *out, s32 *outLen) {
    GHIBuffer buf;
    u16 hdr;
    W96Ssl *s;
    s32 pos;
    s32 outPos;
    u8 *p;
    s32 r;

    pos = 0;
    outPos = 0;
    if (conn == NULL || (s = conn->ssl) == NULL) {
        memcpy(out, in, *inLen);
        *outLen = *inLen;
        *inLen = 0;
        return 1;
    }
    if (s == NULL) {
        return 3;
    }
    if (*inLen > 0) {
        do {
            hdr = 0;
            if ((u32)(*inLen - pos) < 5) {
                break;
            }
            p = in + pos;
            __memcpy(&hdr, p + 3, 2);
            hdr = ((hdr >> 8) & 0xff) | ((hdr << 8) & 0xff00);
            if (*inLen < pos + hdr + 5) {
                break;
            }
            if (ctx->encryptor.sessionEstablished != 0 && *outLen - outPos < hdr) {
                *inLen = pos;
                *outLen = outPos;
                return outPos > 0 ? 1 : 2;
            }
            switch (p[0]) {
            case 0x16:
                pos += 5;
                if (ctx->encryptor.sessionEstablished != 0) {
                    RC4Encrypt((RC4Context *)s->rc4B, in + pos, in + pos, hdr);
                }
                ghiInitReadOnlyBuffer((s32)ctx, (u8 *)&buf, (s32)(in + pos), hdr);
                gsDebugFormat(8, 4, 15, data_0210f8c0);
                r = ghiEncryptorProcessSSLHandshake(ctx, (UnkStruct_020a01f4 *)conn, &buf);
                if (r != 1) {
                    return r;
                }
                break;
            case 0x17:
                pos += 5;
                if (ctx->encryptor.sessionEstablished != 0) {
                    RC4Encrypt((RC4Context *)s->rc4B, in + pos, in + pos, hdr);
                }
                memcpy(out + outPos, in + pos, hdr - 16);
                outPos += hdr - 16;
                break;
            case 0x14:
                pos += 5;
                gsDebugFormat(8, 4, 15, data_0210f8e4);
                gsDebugFormat(8, 0, 8, data_0210f910);
                ctx->encryptor.sessionEstablished = 1;
                break;
            case 0x15:
                pos += 5;
                gsDebugFormat(8, 0, 2, data_0210f938);
                break;
            default:
                return 3;
            }
            pos += hdr;
        } while (pos < *inLen);
    }
    *inLen = pos;
    *outLen = outPos;
    if (*inLen < 0) {
        return 3;
    }
    return 1;
}

s32 ghiCertificateChainIsValid(void) {
    return 1;
}

/* non-void here (its own file defines it void): the return type changes how the 0x10/0x14
   constants are shared in the 0xe branch, and only the non-void form matches */

s32 ghiEncryptorProcessSSLHandshake(GHIConnection *ctx, UnkStruct_020a01f4 *conn, GHIBuffer *b) {
    gsSSL *s = conn->ssl;
    s32 num;
    s32 end;
    u8 *q;
    s32 start;

    while ((start = b->pos) < b->len) {
        char type = 0;

        num = 0;

        if (!ghiReadDataFromBufferFixed(b, &type, 1)) {
            return 3;
        }
        if (type == 2) {
            s32 len = 0;
            s32 val = 0;
            char c = 0;
            s32 n;

            if (s->sessionLen != 0) {
                return 3;
            }
            if (!ghiEncryptorReadNBOLength(b, &len, 3)) {
                return 3;
            }
            if (len > b->len - b->pos) {
                return 3;
            }
            b->pos += 2;
            if (!ghiReadDataFromBufferFixed(b, s->serverRandom, 32)) {
                return 3;
            }
            if (!ghiReadDataFromBufferFixed(b, &c, 1)) {
                return 3;
            }
            if (!ghiReadDataFromBufferFixed(b, s->sessionData, c)) {
                return 3;
            }
            s->sessionLen = c;
            if (!ghiEncryptorReadNBOLength(b, &val, 2)) {
                return 3;
            }
            s->cipherSuite = val;
            if (!ghiReadDataFromBufferFixed(b, &c, 1)) {
                return 3;
            }
            if (c != 0) {
                return 3;
            }
            n = b->pos - start;
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, b->data + start, n);
            GSSHA1Input((GSSHA1Context *)&s->finishHashSHA1, b->data + start, n);
        } else if (type == 0xb) {
            s32 len = 0;
            s32 total = 0;
            s32 n;

            if (!ghiEncryptorReadNBOLength(b, &len, 3)) {
                return 3;
            }
            if (!ghiEncryptorReadNBOLength(b, &total, 3)) {
                return 3;
            }
            if (len != total + 3) {
                return 3;
            }
            end = b->pos + total;
            if (total > b->len - b->pos) {
                return 3;
            }
            while (b->pos < end) {
                s32 certLen = 0;
                s32 certStart;

                if (!ghiEncryptorReadNBOLength(b, &certLen, 3)) {
                    return 3;
                }
                certStart = b->pos;
                if (certLen > b->len - certStart) {
                    return 3;
                }
                if (certLen > 0xffff) {
                    return 3;
                }
                num++;
                if (num == 1) {
                    s32 l = 0;
                    s32 k;
                    s32 cnt;

                    if (!ghiEncryptorParseASN1Sequence(b, &l)) {
                        return 3;
                    }
                    if (!ghiEncryptorParseASN1Sequence(b, &l)) {
                        return 3;
                    }
                    if (b->len - b->pos < 5) {
                        return 3;
                    }
                    if ((u8)b->data[b->pos++] != 0xa0) {
                        return 3;
                    }
                    if ((u8)b->data[b->pos++] != 3) {
                        return 3;
                    }
                    if ((u8)b->data[b->pos++] != 2) {
                        return 3;
                    }
                    if ((u8)b->data[b->pos++] != 1) {
                        return 3;
                    }
                    b->pos++;
                    if ((u8)b->data[b->pos++] != 2) {
                        return 3;
                    }
                    k = (u8)b->data[b->pos++];
                    if (b->pos + k > end) {
                        return 3;
                    }
                    b->pos += k;
                    if (!ghiEncryptorParseASN1Sequence(b, &l)) {
                        return 3;
                    }
                    b->pos += l;
                    if (!ghiEncryptorParseASN1Sequence(b, &l)) {
                        return 3;
                    }
                    b->pos += l;
                    if (!ghiEncryptorParseASN1Sequence(b, &l)) {
                        return 3;
                    }
                    b->pos += l;
                    if (!ghiEncryptorParseASN1Sequence(b, &l)) {
                        return 3;
                    }
                    b->pos += l;
                    if (!ghiEncryptorParseASN1Sequence(b, &l)) {
                        return 3;
                    }
                    if (!ghiEncryptorParseASN1Sequence(b, &l)) {
                        return 3;
                    }
                    if (l != 13) {
                        return 3;
                    }
                    if ((u8)b->data[b->pos++] != 6) {
                        return 3;
                    }
                    if ((u8)b->data[b->pos++] != 9) {
                        return 3;
                    }
                    if (memcmp(b->data + b->pos, kRsaEncryptionOid, 9) != 0) {
                        return 3;
                    }
                    b->pos += 9;
                    if ((u8)b->data[b->pos++] != 5) {
                        return 3;
                    }
                    if ((u8)b->data[b->pos++] != 0) {
                        return 3;
                    }
                    if (end - b->pos < 2) {
                        return 3;
                    }
                    if ((u8)b->data[b->pos++] != 3) {
                        return 3;
                    }
                    if ((u8)b->data[b->pos++] != 0x81) {
                        return 3;
                    }
                    if (k > end - b->pos) {
                        return 3;
                    }
                    b->pos++;
                    if ((u8)b->data[b->pos++] != 0) {
                        return 3;
                    }
                    if (!ghiEncryptorParseASN1Sequence(b, &l)) {
                        return 3;
                    }
                    if (b->data[b->pos++] != 2) {
                        return 3;
                    }
                    if ((b->data[b->pos] & 0x80) == 0x80) {
                        cnt = b->data[b->pos++] & 0x7f;
                        if (cnt > 4) {
                            return 3;
                        }
                        k = 0;
                        while (cnt-- > 0) {
                            k = (k << 8) | (u8)b->data[b->pos++];
                        }
                    } else {
                        k = (u8)b->data[b->pos++];
                    }
                    if (b->pos + k > end) {
                        return 3;
                    }
                    if (b->data[b->pos++] != 0) {
                        return 3;
                    }
                    if ((u32)(k - 1) > 0x800) {
                        return 3;
                    }
                    s->serverPublicKey.modulus.mLength = (u32)(k - 1) / 4;
                    gsLargeIntSetFromMemoryStream((u8 *)&s->serverPublicKey.modulus, (s32)(b->data + b->pos), k - 1);
                    b->pos += k - 1;
                    if (b->data[b->pos++] != 2) {
                        return 3;
                    }
                    if ((b->data[b->pos] & 0x80) == 0x80) {
                        cnt = b->data[b->pos++] & 0x7f;
                        if (cnt > 4) {
                            return 3;
                        }
                        k = 0;
                        while (cnt-- > 0) {
                            k = (k << 8) | (u8)b->data[b->pos++];
                        }
                    } else {
                        k = (u8)b->data[b->pos++];
                    }
                    if (b->pos + k > end) {
                        return 3;
                    }
                    if (k == 0) {
                        return 3;
                    }
                    if ((u32)k > 0x800) {
                        return 3;
                    }
                    s->serverPublicKey.exponent.mLength = (u32)(k - 1) / 4 + 1;
                    gsLargeIntSetFromMemoryStream((u8 *)&s->serverPublicKey.exponent, (s32)(b->data + b->pos), k);
                    b->pos += k;
                }
                b->pos = certStart + certLen;
            }
            if (b->pos != end) {
                return 3;
            }
            if (!((s32 (*)(gsSSL *))ghiCertificateChainIsValid)(s)) {
                return 3;
            }
            n = b->pos - start;
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, b->data + start, n);
            GSSHA1Input((GSSHA1Context *)&s->finishHashSHA1, b->data + start, n);
        } else if (type == 0xe) {
            u8 md5[16];
            u8 sha[20];
            u8 hdr[7];
            s32 len = 0;
            s32 i;
            u8 *p;
            u8 *r;

            if (!ghiEncryptorReadNBOLength(b, &len, 3)) {
                return 3;
            }
            if (len != 0) {
                return 3;
            }
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, b->data + start, b->pos - start);
            GSSHA1Input((GSSHA1Context *)&s->finishHashSHA1, b->data + start, b->pos - start);
            len = s->serverPublicKey.modulus.mLength * 4 + 9;
            while (ctx->sendBuffer.size - ctx->sendBuffer.len < len) {
                if (!ghiResizeBuffer((u8 *)&ctx->sendBuffer, ctx->sendBuffer.sizeIncrement)) {
                    return 3;
                }
            }
            s->premasterSecret[0] = 3;
            s->premasterSecret[1] = 0;
            for (i = 2; i < 48; i++) {
                Util_RandSeed(current_time());
                s->premasterSecret[i] = Util_RandInt(0, 0x100);
            }
            p = (u8 *)ctx->sendBuffer.data + ctx->sendBuffer.len;
            ctx->sendBuffer.len += 9;
            p[0] = 0x16;
            p[1] = 3;
            p[2] = 0;
            ghiEncryptorWriteNBOLength(p + 3, s->serverPublicKey.modulus.mLength * 4 + 4, 2);
            p[5] = 0x10;
            ghiEncryptorWriteNBOLength(p + 6, s->serverPublicKey.modulus.mLength * 4, 3);
            ((void (*)(gsLargeInt_t *, const u8 *, s32, u8 *))gsCryptRSAEncryptBuffer)(&s->serverPublicKey.modulus, s->premasterSecret, 48, (u8 *)ctx->sendBuffer.data + ctx->sendBuffer.len);
            ctx->sendBuffer.len += s->serverPublicKey.modulus.mLength * 4;
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, p + 5, s->serverPublicKey.modulus.mLength * 4 + 4);
            GSSHA1Input((GSSHA1Context *)&s->finishHashSHA1, p + 5, s->serverPublicKey.modulus.mLength * 4 + 4);

            r = (u8 *)ctx->sendBuffer.data + ctx->sendBuffer.len;
            r[0] = 0x14;
            r[1] = 3;
            r[2] = 0;
            r[3] = 0;
            r[4] = 1;
            ctx->sendBuffer.len += 5;
            ctx->sendBuffer.data[ctx->sendBuffer.len++] = 1;
            ghiEncryptorGenerateEncryptionKeys(s);

            q = (u8 *)ctx->sendBuffer.data + ctx->sendBuffer.len;
            q[0] = 0x16;
            q[1] = 3;
            q[2] = 0;
            q[3] = 0;
            q[4] = 0x38;
            ctx->sendBuffer.len += 5;
            ctx->sendBuffer.data[ctx->sendBuffer.len++] = 0x14;
            ghiEncryptorWriteNBOLength(ctx->sendBuffer.data + ctx->sendBuffer.len, 0x24, 3);
            ctx->sendBuffer.len += 3;

            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, data_0210f958, 4);
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, s->masterSecret, 48);
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, data_0210f854, 48);
            MD5Final(md5, (MD5_CTX *)&s->finishHashMD5);
            GSSHA1Input((GSSHA1Context *)&s->finishHashSHA1, data_0210f958, 4);
            GSSHA1Input((GSSHA1Context *)&s->finishHashSHA1, s->masterSecret, 48);
            GSSHA1Input((GSSHA1Context *)&s->finishHashSHA1, data_0210f854, 40);
            GSSHA1Result((GSSHA1Context *)&s->finishHashSHA1, sha);

            MD5Init((u8 *)&s->finishHashMD5);
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, s->masterSecret, 48);
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, data_0210f88c, 48);
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, md5, 16);
            MD5Final(md5, (MD5_CTX *)&s->finishHashMD5);
            GSSHA1Reset((u8 *)&s->finishHashSHA1);
            GSSHA1Input((GSSHA1Context *)&s->finishHashSHA1, s->masterSecret, 48);
            GSSHA1Input((GSSHA1Context *)&s->finishHashSHA1, data_0210f88c, 40);
            GSSHA1Input((GSSHA1Context *)&s->finishHashSHA1, sha, 20);
            GSSHA1Result((GSSHA1Context *)&s->finishHashSHA1, sha);

            __memcpy(ctx->sendBuffer.data + ctx->sendBuffer.len, md5, 16);
            ctx->sendBuffer.len += 16;
            __memcpy(ctx->sendBuffer.data + ctx->sendBuffer.len, sha, 20);
            ctx->sendBuffer.len += 20;

            MD5Init((u8 *)&s->finishHashMD5);
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, s->clientWriteMACSecret, 16);
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, data_0210f854, 48);
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, s->sendSeqNBO, 8);
            hdr[0] = 0x16;
            hdr[1] = 0;
            hdr[2] = 0x28;
            hdr[3] = 0x14;
            hdr[4] = 0;
            hdr[5] = 0;
            hdr[6] = 0x24;
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, hdr, 7);
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, md5, 16);
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, sha, 20);
            MD5Final(md5, (MD5_CTX *)&s->finishHashMD5);
            MD5Init((u8 *)&s->finishHashMD5);
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, s->clientWriteMACSecret, 16);
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, data_0210f88c, 48);
            ((s32 (*)(MD5_CTX *, const void *, u32))MD5Update)((MD5_CTX *)&s->finishHashMD5, md5, 16);
            MD5Final(md5, (MD5_CTX *)&s->finishHashMD5);
            __memcpy(ctx->sendBuffer.data + ctx->sendBuffer.len, md5, 16);
            ctx->sendBuffer.len += 16;

            r = s->sendSeqNBO;
            r[0] = 0;
            r[1] = 0;
            r[2] = 0;
            r[3] = 0;
            r[4] = 0;
            r[5] = 0;
            r[6] = 0;
            r[7] = 0;
            ghiEncryptorWriteNBOLength(s->sendSeqNBO + 4, 1, 4);
            RC4Encrypt((RC4Context *)s->sendRC4, q + 5, q + 5, 0x38);
        } else if (type == 0x14) {
            gsDebugFormat(8, 0, 8, data_0210f960);
            b->pos = b->len;
        } else {
            gsDebugFormat(8, 0, 2, data_0210f98c, type);
            return 3;
        }
    }
    if (start == b->len) {
        return 1;
    }
    return 3;
}

#pragma thumb reset

