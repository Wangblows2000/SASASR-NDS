#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

typedef struct { u8 b[0x58]; } UnkMd5_020a01f4;
typedef struct { u8 b[0x68]; } UnkSha_020a01f4;

typedef struct UnkBig_020a01f4 {
    u32 len;            /* length in words */
    u32 data[0x40];
} UnkBig_020a01f4;

typedef struct UnkSsl_020a01f4 {
    s32 sessionLen;         /* 0x000 */
    u8 session[0x100];      /* 0x004 */
    u16 cipher;             /* 0x104 */
    UnkBig_020a01f4 mod;    /* 0x108 */
    UnkBig_020a01f4 exp;    /* 0x20c */
    u8 seqA[8];             /* 0x310 */
    u8 seqB[8];             /* 0x318 */
    u8 macA[20];            /* 0x320 */
    u8 macB[20];            /* 0x334 */
    u8 pad348[0x3a0 - 0x348];
    u8 rc4A[0x102];         /* 0x3a0 */
    u8 rc4B[0x102];         /* 0x4a2 */
    UnkMd5_020a01f4 md5;    /* 0x5a4 */
    UnkSha_020a01f4 sha;    /* 0x5fc */
    u8 rndA[32];            /* 0x664 */
    u8 rndB[32];            /* 0x684 */
    u8 pre[48];             /* 0x6a4 */
    u8 master[48];          /* 0x6d4 */
} UnkSsl_020a01f4;

typedef struct UnkStruct_020a01f4 {
    UnkSsl_020a01f4 *ssl;
} UnkStruct_020a01f4;

extern const u8 data_020fdfa8[];
extern const u8 data_0210f854[];
extern const u8 data_0210f88c[];
extern const char data_0210f958[];
extern const char data_0210f960[];
extern const char data_0210f98c[];

BOOL func_0209eee8(W34GBuf *b, void *dst, s32 n);
BOOL func_0209f87c(W34GBuf *b, void *out, u32 n);
BOOL func_0209f8c4(W34GBuf *b, s32 *out);
void func_0209b2d0(UnkMd5_020a01f4 *c);
/* non-void here (its own file defines it void): the return type changes how the 0x10/0x14
   constants are shared in the 0xe branch, and only the non-void form matches */
s32 func_0209b2f8(UnkMd5_020a01f4 *c, const void *p, u32 n);
void func_0209b370(u8 *out, UnkMd5_020a01f4 *c);
s32 func_0209d9ac(UnkSha_020a01f4 *c);
s32 func_0209da4c(UnkSha_020a01f4 *c, const void *p, u32 n);
s32 func_0209d9ec(UnkSha_020a01f4 *c, u8 *out);
void func_0209d880(UnkBig_020a01f4 *d, const void *p, u32 n);
void func_0209d950(u8 *state, const u8 *src, u8 *dst, s32 len);
s32 func_020a01f0(UnkSsl_020a01f4 *s);
u32 func_0209c198(void);
void func_0209c228(u32 seed);
u32 func_0209c244(u32 lo, u32 hi);
void func_0209f840(void *dst, u32 val, u32 n);
void func_0209c91c(UnkBig_020a01f4 *key, const u8 *in, s32 len, u8 *out);
void func_0209f960(UnkSsl_020a01f4 *s);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
int func_020e1324(const void *a, const void *b, u32 n);
void *__memcpy(void *, const void *, unsigned long);

s32 func_020a01f4(W34GConn *ctx, UnkStruct_020a01f4 *conn, W34GBuf *b) {
    UnkSsl_020a01f4 *s = conn->ssl;
    s32 num;
    s32 end;
    u8 *q;
    s32 start;

    while ((start = b->pos) < b->len) {
        char type = 0;

        num = 0;

        if (!func_0209eee8(b, &type, 1)) {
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
            if (!func_0209f87c(b, &len, 3)) {
                return 3;
            }
            if (len > b->len - b->pos) {
                return 3;
            }
            b->pos += 2;
            if (!func_0209eee8(b, s->rndA, 32)) {
                return 3;
            }
            if (!func_0209eee8(b, &c, 1)) {
                return 3;
            }
            if (!func_0209eee8(b, s->session, c)) {
                return 3;
            }
            s->sessionLen = c;
            if (!func_0209f87c(b, &val, 2)) {
                return 3;
            }
            s->cipher = val;
            if (!func_0209eee8(b, &c, 1)) {
                return 3;
            }
            if (c != 0) {
                return 3;
            }
            n = b->pos - start;
            func_0209b2f8(&s->md5, b->data + start, n);
            func_0209da4c(&s->sha, b->data + start, n);
        } else if (type == 0xb) {
            s32 len = 0;
            s32 total = 0;
            s32 n;

            if (!func_0209f87c(b, &len, 3)) {
                return 3;
            }
            if (!func_0209f87c(b, &total, 3)) {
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

                if (!func_0209f87c(b, &certLen, 3)) {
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

                    if (!func_0209f8c4(b, &l)) {
                        return 3;
                    }
                    if (!func_0209f8c4(b, &l)) {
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
                    if (!func_0209f8c4(b, &l)) {
                        return 3;
                    }
                    b->pos += l;
                    if (!func_0209f8c4(b, &l)) {
                        return 3;
                    }
                    b->pos += l;
                    if (!func_0209f8c4(b, &l)) {
                        return 3;
                    }
                    b->pos += l;
                    if (!func_0209f8c4(b, &l)) {
                        return 3;
                    }
                    b->pos += l;
                    if (!func_0209f8c4(b, &l)) {
                        return 3;
                    }
                    if (!func_0209f8c4(b, &l)) {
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
                    if (func_020e1324(b->data + b->pos, data_020fdfa8, 9) != 0) {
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
                    if (!func_0209f8c4(b, &l)) {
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
                    s->mod.len = (u32)(k - 1) / 4;
                    func_0209d880(&s->mod, b->data + b->pos, k - 1);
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
                    s->exp.len = (u32)(k - 1) / 4 + 1;
                    func_0209d880(&s->exp, b->data + b->pos, k);
                    b->pos += k;
                }
                b->pos = certStart + certLen;
            }
            if (b->pos != end) {
                return 3;
            }
            if (!func_020a01f0(s)) {
                return 3;
            }
            n = b->pos - start;
            func_0209b2f8(&s->md5, b->data + start, n);
            func_0209da4c(&s->sha, b->data + start, n);
        } else if (type == 0xe) {
            u8 md5[16];
            u8 sha[20];
            u8 hdr[7];
            s32 len = 0;
            s32 i;
            u8 *p;
            u8 *r;

            if (!func_0209f87c(b, &len, 3)) {
                return 3;
            }
            if (len != 0) {
                return 3;
            }
            func_0209b2f8(&s->md5, b->data + start, b->pos - start);
            func_0209da4c(&s->sha, b->data + start, b->pos - start);
            len = s->mod.len * 4 + 9;
            while (ctx->send.cap - ctx->send.len < len) {
                if (!func_0209eaa8(&ctx->send, ctx->send.growBy)) {
                    return 3;
                }
            }
            s->pre[0] = 3;
            s->pre[1] = 0;
            for (i = 2; i < 48; i++) {
                func_0209c228(func_0209c198());
                s->pre[i] = func_0209c244(0, 0x100);
            }
            p = (u8 *)ctx->send.data + ctx->send.len;
            ctx->send.len += 9;
            p[0] = 0x16;
            p[1] = 3;
            p[2] = 0;
            func_0209f840(p + 3, s->mod.len * 4 + 4, 2);
            p[5] = 0x10;
            func_0209f840(p + 6, s->mod.len * 4, 3);
            func_0209c91c(&s->mod, s->pre, 48, (u8 *)ctx->send.data + ctx->send.len);
            ctx->send.len += s->mod.len * 4;
            func_0209b2f8(&s->md5, p + 5, s->mod.len * 4 + 4);
            func_0209da4c(&s->sha, p + 5, s->mod.len * 4 + 4);

            r = (u8 *)ctx->send.data + ctx->send.len;
            r[0] = 0x14;
            r[1] = 3;
            r[2] = 0;
            r[3] = 0;
            r[4] = 1;
            ctx->send.len += 5;
            ctx->send.data[ctx->send.len++] = 1;
            func_0209f960(s);

            q = (u8 *)ctx->send.data + ctx->send.len;
            q[0] = 0x16;
            q[1] = 3;
            q[2] = 0;
            q[3] = 0;
            q[4] = 0x38;
            ctx->send.len += 5;
            ctx->send.data[ctx->send.len++] = 0x14;
            func_0209f840(ctx->send.data + ctx->send.len, 0x24, 3);
            ctx->send.len += 3;

            func_0209b2f8(&s->md5, data_0210f958, 4);
            func_0209b2f8(&s->md5, s->master, 48);
            func_0209b2f8(&s->md5, data_0210f854, 48);
            func_0209b370(md5, &s->md5);
            func_0209da4c(&s->sha, data_0210f958, 4);
            func_0209da4c(&s->sha, s->master, 48);
            func_0209da4c(&s->sha, data_0210f854, 40);
            func_0209d9ec(&s->sha, sha);

            func_0209b2d0(&s->md5);
            func_0209b2f8(&s->md5, s->master, 48);
            func_0209b2f8(&s->md5, data_0210f88c, 48);
            func_0209b2f8(&s->md5, md5, 16);
            func_0209b370(md5, &s->md5);
            func_0209d9ac(&s->sha);
            func_0209da4c(&s->sha, s->master, 48);
            func_0209da4c(&s->sha, data_0210f88c, 40);
            func_0209da4c(&s->sha, sha, 20);
            func_0209d9ec(&s->sha, sha);

            __memcpy(ctx->send.data + ctx->send.len, md5, 16);
            ctx->send.len += 16;
            __memcpy(ctx->send.data + ctx->send.len, sha, 20);
            ctx->send.len += 20;

            func_0209b2d0(&s->md5);
            func_0209b2f8(&s->md5, s->macA, 16);
            func_0209b2f8(&s->md5, data_0210f854, 48);
            func_0209b2f8(&s->md5, s->seqA, 8);
            hdr[0] = 0x16;
            hdr[1] = 0;
            hdr[2] = 0x28;
            hdr[3] = 0x14;
            hdr[4] = 0;
            hdr[5] = 0;
            hdr[6] = 0x24;
            func_0209b2f8(&s->md5, hdr, 7);
            func_0209b2f8(&s->md5, md5, 16);
            func_0209b2f8(&s->md5, sha, 20);
            func_0209b370(md5, &s->md5);
            func_0209b2d0(&s->md5);
            func_0209b2f8(&s->md5, s->macA, 16);
            func_0209b2f8(&s->md5, data_0210f88c, 48);
            func_0209b2f8(&s->md5, md5, 16);
            func_0209b370(md5, &s->md5);
            __memcpy(ctx->send.data + ctx->send.len, md5, 16);
            ctx->send.len += 16;

            r = s->seqA;
            r[0] = 0;
            r[1] = 0;
            r[2] = 0;
            r[3] = 0;
            r[4] = 0;
            r[5] = 0;
            r[6] = 0;
            r[7] = 0;
            func_0209f840(s->seqA + 4, 1, 4);
            func_0209d950(s->rc4A, q + 5, q + 5, 0x38);
        } else if (type == 0x14) {
            func_0209c578(8, 0, 8, data_0210f960);
            b->pos = b->len;
        } else {
            func_0209c578(8, 0, 2, data_0210f98c, type);
            return 3;
        }
    }
    if (start == b->len) {
        return 1;
    }
    return 3;
}

#pragma thumb reset
