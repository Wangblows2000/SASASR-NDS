#include <nitro/types.h>
#include "w96/ssl.h"
#include "w34/gbuf.h"

#pragma thumb on

typedef struct UnkStruct_020a0020 {
    W96Ssl *ssl;        /* 0x00 */
} UnkStruct_020a0020;

typedef struct UnkCtx_020a0020 {
    u8 pad0[0x19c];
    s32 encrypted;      /* 0x19c */
} UnkCtx_020a0020;

extern const char data_0210f8c0[];
extern const char data_0210f8e4[];
extern const char data_0210f910[];
extern const char data_0210f938[];

void ghiInitReadOnlyBuffer(UnkCtx_020a0020 *ctx, W34GBuf *b, u8 *data, s32 len);
s32 ghiEncryptorProcessSSLHandshake(UnkCtx_020a0020 *ctx, UnkStruct_020a0020 *conn, W34GBuf *b);

s32 ghiEncryptorSslDecryptFunc(UnkCtx_020a0020 *ctx, UnkStruct_020a0020 *conn, u8 *in, s32 *inLen, u8 *out, s32 *outLen) {
    W34GBuf buf;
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
            if (ctx->encrypted != 0 && *outLen - outPos < hdr) {
                *inLen = pos;
                *outLen = outPos;
                return outPos > 0 ? 1 : 2;
            }
            switch (p[0]) {
            case 0x16:
                pos += 5;
                if (ctx->encrypted != 0) {
                    RC4Encrypt(s->rc4B, in + pos, in + pos, hdr);
                }
                ghiInitReadOnlyBuffer(ctx, &buf, in + pos, hdr);
                gsDebugFormat(8, 4, 15, data_0210f8c0);
                r = ghiEncryptorProcessSSLHandshake(ctx, conn, &buf);
                if (r != 1) {
                    return r;
                }
                break;
            case 0x17:
                pos += 5;
                if (ctx->encrypted != 0) {
                    RC4Encrypt(s->rc4B, in + pos, in + pos, hdr);
                }
                memcpy(out + outPos, in + pos, hdr - 16);
                outPos += hdr - 16;
                break;
            case 0x14:
                pos += 5;
                gsDebugFormat(8, 4, 15, data_0210f8e4);
                gsDebugFormat(8, 0, 8, data_0210f910);
                ctx->encrypted = 1;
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

#pragma thumb reset
