#include <nitro/types.h>
#include <w34/gbuf.h>

typedef struct {
    char s[11];
} NumStr_020a2b38;

typedef struct {
    u8 pad0[0xc];
    s32 mode;               /* 0x0c */
    s32 state;              /* 0x10 */
    u8 pad14[0x18 - 0x14];
    char *host;             /* 0x18 */
    u8 pad1c[0x20 - 0x1c];
    u16 port;               /* 0x20 */
    u8 pad22[0x3c - 0x22];
    s32 err;                /* 0x3c */
    u8 pad40[0x4c - 0x40];
    s32 sock;               /* 0x4c */
    s32 sockErr;            /* 0x50 */
    u8 pad54[0x9c - 0x54];
    W34GBuf recv;           /* 0x9c */
    W34GBuf fileBuf;        /* 0xc0 */
    u8 pade4[0x114 - 0xe4];
    s32 status;             /* 0x114 */
    u8 pad118[0x11c - 0x118];
    s32 hdrOff;             /* 0x11c */
    s32 failed;             /* 0x120 */
    u8 pad124[0x128 - 0x124];
    s32 contentLen;         /* 0x128 */
    char *redirect;         /* 0x12c */
    s32 redirects;          /* 0x130 */
    s32 chunked;            /* 0x134 */
    u8 chunkState;          /* 0x138 */
    u8 pad139[0x144 - 0x139];
    s32 chunk144;           /* 0x144 */
    s32 chunk148;           /* 0x148 */
    s32 chunk14c;           /* 0x14c */
    u8 pad150[0x17c - 0x150];
    s32 pending;            /* 0x17c */
    u8 pad180[0x194 - 0x180];
    s32 toFile;             /* 0x194 */
} Conn_020a2b38;

extern char data_0210fec0[];
extern char data_0210fd98[];
extern char data_0210fed4[];
extern char data_0210fed8[];
extern char data_0210fee0[];
extern u16 data_02102e5c[];
extern char data_0210feec[];
extern char data_0210fefc[];
extern NumStr_020a2b38 data_020fdfc8;
extern char data_0210ff0c[];

void func_0209c578(s32 a, s32 b, s32 c, const char *msg);
void *func_0209c67c(u32 size);
void func_0209c69c(void *p);
s32 func_0209f0f4(Conn_020a2b38 *c, char *buf, s32 *len);
BOOL func_0209efec(Conn_020a2b38 *c);
void func_0209ee4c(W34GBuf *b);
void func_0209ef70(Conn_020a2b38 *c, char *buf, s32 len);
s32 func_020e392c(const char *a, const char *b, u32 n);
char *func_020e3a28(const char *s, const char *sub);
void func_020e12ac(void *dst, const void *src, u32 n);
u32 func_020e378c(const char *s);
char *func_0209c140(const char *s);
s32 func_020d680c(char *dst, const char *fmt, ...);
s32 func_020e49ac(const char *s);
s32 func_0209be4c(s32 sock);
void func_020a2974(Conn_020a2b38 *c, char *buf, s32 len);

static inline s32 IsSpace_020a2b38(s32 ch)
{
    if (ch < 0 || ch >= 0x80) {
        return 0;
    }
    return data_02102e5c[ch] & 0x100;
}

#pragma thumb on
#pragma opt_common_subs off

void func_020a2b38(Conn_020a2b38 *c)
{
    NumStr_020a2b38 maxStr;
    s32 len;
    s32 hdrOff;
    char *buf;
    char *body;
    s32 rest;
    char *clen;
    char *data;
    char *end;
    char *p;
    char *q;
    s32 r;
    s32 crlf;
    s32 n;
    s32 maxLen;
    s32 cls;
    char *base;

    crlf = 1;
    func_0209c578(8, 3, 0x10, data_0210fec0);
    buf = func_0209c67c(0x1000);
    if (buf == NULL) {
        c->failed = 1;
        c->err = 1;
        return;
    }
    len = 0x1000;
    r = func_0209f0f4(c, buf, &len);
    if (r == 3 || r == 1) {
        goto done;
    }
    if (r == 0) {
        if (c->toFile) {
            if (!func_0209ebc0(&c->fileBuf, buf, len)) {
                goto done;
            }
            if (!func_0209efec(c)) {
                c->failed = 1;
                c->err = 0x11;
                goto done;
            }
        } else if (!func_0209ebc0(&c->recv, buf, len)) {
            goto done;
        }
    }
    data = c->recv.data;
    hdrOff = c->hdrOff;
    if (c->status / 100 == 1 && (func_020e392c(data + hdrOff, data_0210fd98, 2) == 0 || func_020e392c(data + hdrOff, data_0210fed4, 2) == 0)) {
        crlf = 0;
        end = data + hdrOff;
    } else {
        end = func_020e3a28(data + hdrOff, data_0210fed8);
    }
    if (end == NULL) {
        end = func_020e3a28(data + hdrOff, data_0210fed4);
    }
    if (end != NULL) {
        if (crlf == 1) {
            end += 2;
        }
        *end = 0;
        body = end + 2;
        base = c->recv.data;
        rest = c->recv.len - (body - base);
        c->recv.len = end - base + 1;
        c->recv.pos = end - base + 1;
        cls = c->status / 100;
        if (cls == 1) {
            if (rest != 0) {
                func_020e12ac(c->recv.data, body, rest + 1);
                c->recv.len = rest;
            } else {
                func_0209ee4c(&c->recv);
            }
            if (c->pending) {
                c->pending = 0;
                c->state = 6;
                func_0209ef70(c, NULL, 0);
            }
            c->state = 8;
            func_0209ef70(c, NULL, 0);
            goto done;
        }
        if (cls == 3) {
            if (c->redirects > 10) {
                c->failed = 1;
                c->err = 0xb;
                goto done;
            }
            p = func_020e3a28(data + hdrOff, data_0210fee0);
            if (p != NULL) {
                p += 9;
                while (IsSpace_020a2b38(*p)) {
                    p++;
                }
                q = p;
                while (*q && !IsSpace_020a2b38(*q)) {
                    q++;
                }
                *q = 0;
                if (*p == '/') {
                    n = func_020e378c(c->host);
                    r = func_020e378c(p);
                    c->redirect = func_0209c67c(n + 0xe + r);
                    if (c->redirect == NULL) {
                        c->failed = 1;
                        c->err = 1;
                    }
                    func_020d680c(c->redirect, data_0210feec, c->host, c->port, p);
                    goto done;
                }
                c->redirect = func_0209c140(p);
                if (c->redirect != NULL) {
                    goto done;
                }
                c->failed = 1;
                c->err = 1;
                goto done;
            }
        }
        clen = func_020e3a28(data + hdrOff, data_0210fefc);
        if (clen != NULL) {
            maxStr = data_020fdfc8;
            p = clen + 0x10;
            q = p;
            maxLen = func_020e378c(maxStr.s);
            while (q != NULL && *q != 0 && *q != '\n' && *q != '\r' && *q != ' ') {
                q++;
            }
            n = q - p;
            if (n > maxLen) {
                c->failed = 1;
                c->err = 0x10;
                goto done;
            }
            if (maxLen == n && func_020e392c(p, maxStr.s, n) >= 0) {
                c->failed = 1;
                c->err = 0x10;
                goto done;
            }
            c->contentLen = func_020e49ac(p);
        }
        c->chunked = func_020e3a28(data + hdrOff, data_0210ff0c) ? 1 : 0;
        if (c->chunked) {
            c->chunkState = 0;
            c->chunk144 = 0;
            c->chunk148 = 0;
            c->chunk14c = 0;
        }
        if ((u32)(c->mode - 3) <= 1) {
            c->failed = 1;
            goto done;
        }
        c->state = 10;
        if (clen != NULL && c->contentLen == 0) {
            c->failed = 1;
            goto done;
        }
        if (rest > 0) {
            func_020a2974(c, body, rest);
        }
    } else if (r == 2) {
        c->failed = 1;
        c->err = 7;
        c->sockErr = func_0209be4c(c->sock);
    }
done:
    func_0209c69c(buf);
}

#pragma opt_common_subs reset
#pragma thumb reset
