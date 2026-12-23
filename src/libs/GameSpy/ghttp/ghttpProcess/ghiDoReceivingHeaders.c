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
extern u16 __ctype_mapC[];
extern char data_0210feec[];
extern char data_0210fefc[];
extern NumStr_020a2b38 data_020fdfc8;
extern char data_0210ff0c[];

void gsDebugFormat(s32 a, s32 b, s32 c, const char *msg);
void *gsimalloc(u32 size);
void gsifree(void *p);
s32 ghiDoReceive(Conn_020a2b38 *c, char *buf, s32 *len);
BOOL ghiDecryptReceivedData(Conn_020a2b38 *c);
void ghiResetBuffer(W34GBuf *b);
void ghiCallProgressCallback(Conn_020a2b38 *c, char *buf, s32 len);
s32 strncmp(const char *a, const char *b, u32 n);
char *strstr(const char *s, const char *sub);
void memmove(void *dst, const void *src, u32 n);
u32 strlen(const char *s);
char *goastrdup(const char *s);
s32 OS_SPrintf(char *dst, const char *fmt, ...);
s32 atoi(const char *s);
s32 GOAGetLastError(s32 sock);
void ghiProcessIncomingFileData(Conn_020a2b38 *c, char *buf, s32 len);

static inline s32 IsSpace_020a2b38(s32 ch)
{
    if (ch < 0 || ch >= 0x80) {
        return 0;
    }
    return __ctype_mapC[ch] & 0x100;
}

#pragma thumb on
#pragma opt_common_subs off

void ghiDoReceivingHeaders(Conn_020a2b38 *c)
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
    gsDebugFormat(8, 3, 0x10, data_0210fec0);
    buf = gsimalloc(0x1000);
    if (buf == NULL) {
        c->failed = 1;
        c->err = 1;
        return;
    }
    len = 0x1000;
    r = ghiDoReceive(c, buf, &len);
    if (r == 3 || r == 1) {
        goto done;
    }
    if (r == 0) {
        if (c->toFile) {
            if (!ghiAppendDataToBuffer(&c->fileBuf, buf, len)) {
                goto done;
            }
            if (!ghiDecryptReceivedData(c)) {
                c->failed = 1;
                c->err = 0x11;
                goto done;
            }
        } else if (!ghiAppendDataToBuffer(&c->recv, buf, len)) {
            goto done;
        }
    }
    data = c->recv.data;
    hdrOff = c->hdrOff;
    if (c->status / 100 == 1 && (strncmp(data + hdrOff, data_0210fd98, 2) == 0 || strncmp(data + hdrOff, data_0210fed4, 2) == 0)) {
        crlf = 0;
        end = data + hdrOff;
    } else {
        end = strstr(data + hdrOff, data_0210fed8);
    }
    if (end == NULL) {
        end = strstr(data + hdrOff, data_0210fed4);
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
                memmove(c->recv.data, body, rest + 1);
                c->recv.len = rest;
            } else {
                ghiResetBuffer(&c->recv);
            }
            if (c->pending) {
                c->pending = 0;
                c->state = 6;
                ghiCallProgressCallback(c, NULL, 0);
            }
            c->state = 8;
            ghiCallProgressCallback(c, NULL, 0);
            goto done;
        }
        if (cls == 3) {
            if (c->redirects > 10) {
                c->failed = 1;
                c->err = 0xb;
                goto done;
            }
            p = strstr(data + hdrOff, data_0210fee0);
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
                    n = strlen(c->host);
                    r = strlen(p);
                    c->redirect = gsimalloc(n + 0xe + r);
                    if (c->redirect == NULL) {
                        c->failed = 1;
                        c->err = 1;
                    }
                    OS_SPrintf(c->redirect, data_0210feec, c->host, c->port, p);
                    goto done;
                }
                c->redirect = goastrdup(p);
                if (c->redirect != NULL) {
                    goto done;
                }
                c->failed = 1;
                c->err = 1;
                goto done;
            }
        }
        clen = strstr(data + hdrOff, data_0210fefc);
        if (clen != NULL) {
            maxStr = data_020fdfc8;
            p = clen + 0x10;
            q = p;
            maxLen = strlen(maxStr.s);
            while (q != NULL && *q != 0 && *q != '\n' && *q != '\r' && *q != ' ') {
                q++;
            }
            n = q - p;
            if (n > maxLen) {
                c->failed = 1;
                c->err = 0x10;
                goto done;
            }
            if (maxLen == n && strncmp(p, maxStr.s, n) >= 0) {
                c->failed = 1;
                c->err = 0x10;
                goto done;
            }
            c->contentLen = atoi(p);
        }
        c->chunked = strstr(data + hdrOff, data_0210ff0c) ? 1 : 0;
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
            ghiProcessIncomingFileData(c, body, rest);
        }
    } else if (r == 2) {
        c->failed = 1;
        c->err = 7;
        c->sockErr = GOAGetLastError(c->sock);
    }
done:
    gsifree(buf);
}

#pragma opt_common_subs reset
#pragma thumb reset
