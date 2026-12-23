#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    char buf[0x80];
} UnkParser_02056994;

extern char data_021092cc[];
char *AudioUtil_MemChr(const char *s, s32 c, u32 n);
s32 AudioUtil_MemCmp(const char *a, const char *b, u32 n);
void AudioUtil_MemCpy(char *dst, const char *src, u32 n);
u32 AudioUtil_StrLen(const char *s);
char *AudioMemory_Find(const char *s, u32 n, const char *key, u32 keylen);
char *AudioXmlParser_ParseQuotedValue(UnkParser_02056994 *self, char *start, char *end, u32 *outLen);
s32 AudioXmlParser_DispatchEvent(UnkParser_02056994 *o, s32 type, const char *s);
char *AudioXmlParser_ParseElements(UnkParser_02056994 *ctx, char *s, u32 len);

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

char *AudioXmlParser_ParseElements(UnkParser_02056994 *ctx, char *s, u32 len) {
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
        lt = AudioUtil_MemChr(s, '<', end - s);
        if (lt == 0) {
            return 0;
        }
        gt = AudioUtil_MemChr(s, '>', end - s);
        if (gt == 0) {
            return 0;
        }
        if (AudioUtil_MemCmp(lt, data_021092cc, 4) == 0) {
            s = gt + 1;
        } else {
            name = lt + 1;
            nlen = IdentLen_02056994(name, gt - name);
            if (nlen < 0x80) {
                AudioUtil_MemCpy(ctx->buf, name, nlen);
                ctx->buf[nlen] = 0;
                AudioXmlParser_DispatchEvent(ctx, 2, ctx->buf);
            }
            s = name + nlen;
            while (s != 0) {
                eq = AudioUtil_MemChr(s, '=', gt - s);
                if (eq != 0) {
                    key = ParseName_02056994(s, eq, &klen);
                    vlen = 0;
                    val = AudioXmlParser_ParseQuotedValue(ctx, eq + 1, gt, &vlen);
                    if (nlen < 0x80) {
                        AudioUtil_MemCpy(ctx->buf, key, klen);
                        ctx->buf[klen] = 0;
                        AudioXmlParser_DispatchEvent(ctx, 5, ctx->buf);
                    }
                    if (nlen < 0x80) {
                        AudioUtil_MemCpy(ctx->buf, val, vlen);
                        ctx->buf[vlen] = 0;
                        AudioXmlParser_DispatchEvent(ctx, 6, ctx->buf);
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
                AudioXmlParser_DispatchEvent(ctx, 4, 0);
                s = gt + 1;
            } else {
                tag[0] = '<';
                tag[1] = '/';
                if (nlen > 0x1c) {
                    nlen = 0x1c;
                }
                AudioUtil_MemCpy(tag + 2, name, nlen);
                tag[nlen + 2] = '>';
                tag[nlen + 3] = 0;
                close = AudioMemory_Find(name, end - name, tag, AudioUtil_StrLen(tag));
                if (close == 0) {
                    return 0;
                }
                AudioXmlParser_ParseElements(ctx, gt + 1, close - (gt + 1));
                AudioXmlParser_DispatchEvent(ctx, 4, 0);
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
