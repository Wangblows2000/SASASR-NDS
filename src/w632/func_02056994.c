#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    char buf[0x80];
} UnkParser_02056994;

extern char data_021092cc[];
char *func_02057074(const char *s, s32 c, u32 n);
s32 func_02057184(const char *a, const char *b, u32 n);
void func_0205707c(char *dst, const char *src, u32 n);
u32 func_0205706c(const char *s);
char *func_02056768(const char *s, u32 n, const char *key, u32 keylen);
char *func_02056c0c(UnkParser_02056994 *self, char *start, char *end, u32 *outLen);
s32 func_02056c84(UnkParser_02056994 *o, s32 type, const char *s);
char *func_02056994(UnkParser_02056994 *ctx, char *s, u32 len);

static inline BOOL IsIdent_02056994(const char *p) {
    s8 c = p[0];
    BOOL r;
    if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_')) {
        r = FALSE;
    } else {
        r = TRUE;
    }
    return r;
}

static inline char *IdentEnd_02056994(char *p, u32 n) {
    char *q = p;
    for (; q < p + n; q++) {
        if (!IsIdent_02056994(q)) {
            return q;
        }
    }
    return 0;
}

static inline u32 IdentLen_02056994(char *p, u32 n) {
    char *q = IdentEnd_02056994(p, n);
    if (q != 0) {
        return q - p;
    }
    return n;
}
static inline char *SkipWs_02056994(char *p, s32 n) {
    char *e;
    if (p == 0) {
        return 0;
    }
    e = p + (n - 1);
    for (; p <= e; p++) {
        s8 c = p[0];
        if (c != '\r' && c != '\n' && c != ' ' && c != '\t') {
            return p;
        }
    }
    return 0;
}

static inline char *ParseName_02056994(char *start, char *end, u32 *outLen) {
    char *p;
    char *q;
    s32 len;
    if (start == 0 || end == 0) {
        *outLen = 0;
        return 0;
    }
    len = end - start;
    p = SkipWs_02056994(start, len);
    if (p == 0) {
        *outLen = 0;
        return 0;
    }
    q = IdentEnd_02056994(p, end - p);
    if (q == 0) {
        q = end;
    }
    *outLen = q - p;
    return p;
}

char *func_02056994(UnkParser_02056994 *ctx, char *s, u32 len) {
    char tag[0x20];
    u32 vlen;
    char *end;
    char *lt;
    char *gt;
    char *name;
    char *val;
    u32 nlen;
    char *eq;
    u32 klen;
    char *key;
    char *close;

    if (s == 0) {
        return 0;
    }
    end = s + len;
    while (s != 0) {
        lt = func_02057074(s, '<', end - s);
        if (lt == 0) {
            return 0;
        }
        gt = func_02057074(s, '>', end - s);
        if (gt == 0) {
            return 0;
        }
        if (func_02057184(lt, data_021092cc, 4) == 0) {
            s = gt + 1;
        } else {
            name = lt + 1;
            nlen = IdentLen_02056994(name, gt - name);
            if (nlen < 0x80) {
                func_0205707c(ctx->buf, name, nlen);
                ctx->buf[nlen] = 0;
                func_02056c84(ctx, 2, ctx->buf);
            }
            s = name + nlen;
            while (s != 0) {
                eq = func_02057074(s, '=', gt - s);
                if (eq != 0) {
                    key = ParseName_02056994(s, eq, &klen);
                    vlen = 0;
                    val = func_02056c0c(ctx, eq + 1, gt, &vlen);
                    if (nlen < 0x80) {
                        func_0205707c(ctx->buf, key, klen);
                        ctx->buf[klen] = 0;
                        func_02056c84(ctx, 5, ctx->buf);
                    }
                    if (nlen < 0x80) {
                        func_0205707c(ctx->buf, val, vlen);
                        ctx->buf[vlen] = 0;
                        func_02056c84(ctx, 6, ctx->buf);
                    }
                    s = val + vlen + 1;
                    if (s >= gt) {
                        s = 0;
                    }
                } else {
                    s = 0;
                }
            }
            if (gt[-1] == '/') {
                func_02056c84(ctx, 4, 0);
                s = gt + 1;
            } else {
                tag[0] = '<';
                tag[1] = '/';
                if (nlen > 0x1c) {
                    nlen = 0x1c;
                }
                func_0205707c(tag + 2, name, nlen);
                tag[nlen + 2] = '>';
                tag[nlen + 3] = 0;
                close = func_02056768(name, end - name, tag, func_0205706c(tag));
                if (close == 0) {
                    return 0;
                }
                func_02056994(ctx, gt + 1, close - (gt + 1));
                func_02056c84(ctx, 4, 0);
                s = close + (nlen + 3);
            }
        }
        if (s >= end) {
            return s;
        }
    }
    return 0;
}

#pragma thumb reset
