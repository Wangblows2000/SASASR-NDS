// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/AudioXmlParser.h"
#include "engine/Audio/AudioMemoryFind.h"
#include "engine/Audio/AudioUtil.h"

typedef struct UnkSlot_020567e8 UnkSlot_020567e8;

struct UnkSlot_020567e8 {
    u8 used;
    u8 pad[0x7f];
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

void AudioXmlParser_ctor(AudioXmlParser *o) {
    s32 i;
    o->vtable = (void **)AudioXmlParser_vtable;
    o->depth = 0;
    o->elementCount = 0;
    for (i = 0; i < 12; i++) {
        ((UnkSlot_020567e8 *)&o->elementNames)[i].used = 0;
        o->elementDepths[i] = -1;
    }
    o->attributeName[0] = 0;
}

void AudioXmlParser_dtor(void) {
}

s32 AudioXmlParser_deletingDtor(s32 p0) {
    ((void (*)(...))_ZdlPv)();
    return (s32)p0;
}

void AudioXmlParser_dtorBase(void) {
}

#pragma thumb reset

/* skip CR/LF/space/tab in p[0..n-1]; NULL if none left (inlined in the text parsers at 0x020568xx) */
static inline char *SkipWs_w16(char *p, s32 n) {
    char *last;
    char c;
    if (p == NULL) {
        return (char *)NULL;
    }
    last = p + (n - 1);
    for (; p <= last; p++) {
        c = *p;
        if (c != '\r' && c != '\n' && c != ' ' && c != '\t') {
            return p;
        }
    }
    return (char *)NULL;
}

#pragma thumb on

s32 AudioXmlParser_Parse(void *o, char *buf, s32 len) {
    s32 b;
    s32 a;
    char *end;
    char *p;
    char *q;
    b = 0x1000;
    a = 1;
    end = buf + len;
    p = AudioXmlParser_ParseDeclaration(o, buf, len, &b, (u32 *)&a);
    if (p == NULL) {
        return 1;
    }
    if (a != 1) {
        return 1;
    }
    q = p + 1;
    while (q != NULL) {
        q = SkipWs_w16(q, end - p);
        if (q == NULL) {
            break;
        }
        q = AudioXmlParser_ParseElements((AudioXmlParser *)o, q, end - q);
    }
    return 0;
}

char *AudioXmlParser_ParseDeclaration(void *unused, char *s, u32 len, s32 *out1, u32 *out2)
{
    char *end;
    u32 n;
    char *p;
    char *q;

    if (((s32 (*)(const char *, const char *, u32))AudioUtil_MemCmp)(s, data_021092ac, 5) != 0) {
        return (char *)NULL;
    }
    end = AudioMemory_Find(s, len, (const u8 *)data_021092b4, 2);
    if (end == NULL) {
        return (char *)NULL;
    }
    n = end - s;
    p = AudioMemory_Find(s, n, (const u8 *)data_021092b8, 7);
    if (p != NULL) {
        q = ((char * (*)(const char *, s32, u32))AudioUtil_MemChr)(p, '"', end - p);
        if (q != NULL) {
            char *q1 = q + 1;
            if (((char * (*)(const char *, s32, u32))AudioUtil_MemChr)(q1, '"', end - q1) != NULL) {
                s32 v;
                AudioUtil_ParseFixed(&v, q1);
                *out1 = v;
            }
        }
    }
    p = AudioMemory_Find(s, n, (const u8 *)data_021092c0, 8);
    if (p != NULL) {
        q = ((char * (*)(const char *, s32, u32))AudioUtil_MemChr)(p, '"', end - p);
        if (q != NULL) {
            char *q1 = q + 1;
            char *r = ((char * (*)(const char *, s32, u32))AudioUtil_MemChr)(q1, '"', end - q1);
            if (r != NULL) {
                u32 i;
                u32 l;
                i = 0;
                l = r - q1;
                for (; i < 2; i++) {
                    if (((s32 (*)(const char *, const char *, u32))AudioUtil_MemCmp)(q1, kXmlEncodings[i], l) == 0) {
                        *out2 = i;
                        break;
                    }
                }
            }
        }
    }
    return end + 2;
}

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

char *AudioXmlParser_ParseElements(AudioXmlParser *ctx, char *s, u32 len) {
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
        lt = ((char * (*)(const char *, s32, u32))AudioUtil_MemChr)(s, '<', end - s);
        if (lt == 0) {
            return 0;
        }
        gt = ((char * (*)(const char *, s32, u32))AudioUtil_MemChr)(s, '>', end - s);
        if (gt == 0) {
            return 0;
        }
        if (((s32 (*)(const char *, const char *, u32))AudioUtil_MemCmp)(lt, data_021092cc, 4) == 0) {
            s = gt + 1;
        } else {
            name = lt + 1;
            nlen = IdentLen_02056994(name, gt - name);
            if (nlen < 0x80) {
                ((void (*)(char *, const char *, u32))AudioUtil_MemCpy)(ctx->buffer, name, nlen);
                ctx->buffer[nlen] = 0;
                AudioXmlParser_DispatchEvent((UnkParser_02056c84 *)ctx, 2, ctx->buffer);
            }
            s = name + nlen;
            while (s != 0) {
                eq = ((char * (*)(const char *, s32, u32))AudioUtil_MemChr)(s, '=', gt - s);
                if (eq != 0) {
                    key = ParseName_02056994(s, eq, &klen);
                    vlen = 0;
                    val = AudioXmlParser_ParseQuotedValue(ctx, eq + 1, gt, (s32 *)&vlen);
                    if (nlen < 0x80) {
                        ((void (*)(char *, const char *, u32))AudioUtil_MemCpy)(ctx->buffer, key, klen);
                        ctx->buffer[klen] = 0;
                        AudioXmlParser_DispatchEvent((UnkParser_02056c84 *)ctx, 5, ctx->buffer);
                    }
                    if (nlen < 0x80) {
                        ((void (*)(char *, const char *, u32))AudioUtil_MemCpy)(ctx->buffer, val, vlen);
                        ctx->buffer[vlen] = 0;
                        AudioXmlParser_DispatchEvent((UnkParser_02056c84 *)ctx, 6, ctx->buffer);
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
                AudioXmlParser_DispatchEvent((UnkParser_02056c84 *)ctx, 4, 0);
                s = gt + 1;
            } else {
                tag[0] = '<';
                tag[1] = '/';
                if (nlen > 0x1c) {
                    nlen = 0x1c;
                }
                ((void (*)(char *, const char *, u32))AudioUtil_MemCpy)(tag + 2, name, nlen);
                tag[nlen + 2] = '>';
                tag[nlen + 3] = 0;
                close = AudioMemory_Find(name, end - name, (const u8 *)tag, ((u32 (*)(const char *))AudioUtil_StrLen)(tag));
                if (close == 0) {
                    return 0;
                }
                AudioXmlParser_ParseElements(ctx, gt + 1, close - (gt + 1));
                AudioXmlParser_DispatchEvent((UnkParser_02056c84 *)ctx, 4, 0);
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

/* skip CR/LF/space/tab in p[0..n-1]; NULL if none left (inlined in the text parsers at 0x020568xx) */

#pragma thumb on

char *AudioXmlParser_ParseQuotedValue(void *self, char *start, char *end, s32 *outLen) {
    char *p;
    char *q;
    char *s;
    s32 len;
    if (start == NULL || end == NULL) {
        *outLen = 0;
        return (char *)NULL;
    }
    len = end - start;
    p = SkipWs_w16(start, len);
    if (p == NULL) {
        *outLen = 0;
        return (char *)NULL;
    }
    if (*p != '"' && *p != '\'') {
        *outLen = 0;
        return (char *)NULL;
    }
    s = p + 1;
    q = ((char * (*)(const char *, s32, u32))AudioUtil_MemChr)(s, *p, end - s);
    if (q == NULL) {
        *outLen = 0;
        return (char *)NULL;
    }
    *outLen = q - s;
    return s;
}

struct UnkParser_02056c84 {
    virtual void v0();
    virtual void v1();
    virtual s32 v2(const char *s);
    virtual s32 v3(const char *s);
    virtual s32 v4(const char *s);
    virtual s32 v5(const char *s);
    virtual s32 v6(const char *s);
    virtual s32 v7(const char *s);
    virtual s32 v8(const char *s);
    u8 pad4[0x80];
    s32 depth;          /* 0x84 */
    u32 count;          /* 0x88 */
    char names[12][0x80]; /* 0x8c */
    s32 ids[12];        /* 0x68c */
};

extern "C" s32 AudioXmlParser_DispatchEvent(UnkParser_02056c84 *o, s32 type, const char *s)
{
    BOOL err = FALSE;
    s32 ret = 0;
    switch (type) {
    case 2:
        o->depth++;
        if (o->count >= 12) {
            err = TRUE;
        } else {
            ((void (*)(char *, const char *, s32))AudioUtil_StrNCpy)(o->names[o->count], s, 0x20);
            o->ids[o->count] = o->depth;
            o->count++;
        }
        if (err) {
            return TRUE;
        }
        ret = o->v2(s);
        break;
    case 3:
        ret = o->v3(s);
        break;
    case 4:
        ret = o->v4(s);
        if (o->ids == NULL) {
            err = TRUE;
        } else {
            o->count--;
            o->names[o->count][0] = 0;
            o->ids[o->count] = -1;
        }
        if (err) {
            return TRUE;
        }
        o->depth--;
        break;
    case 0:
        ret = o->v5(s);
        break;
    case 1:
        ret = o->v6(s);
        break;
    case 5:
        ret = o->v7(s);
        break;
    case 6:
        ret = o->v8(s);
        break;
    }
    return ret;
}

s32 AudioXmlParser_GetElementName(s32 p0, s32 p1) {
    if ((s32)p1 > 0) {
        return 0;
    }
    return ((s32)((u8 *)p0 + 0x8c) + (((*(u32 *)((u8 *)p0 + 0x84) + (s32)p1) - 0x1) << 7));
}

s32 AudioXmlParser_OnElementStart(void) {
    return 0;
}

s32 AudioXmlParser_unk_02056dac(void) {
    return 0;
}

s32 AudioXmlParser_OnElementEnd(void) {
    return 0;
}

s32 AudioXmlParser_unk_02056db4(void) {
    return 0;
}

s32 AudioXmlParser_unk_02056db8(void) {
    return 0;
}

s32 AudioXmlParser_OnAttributeName(s32 p0, s32 p1) {
    ((s32 (*)(...))AudioUtil_StrNCpy)(((u8 *)p0 + 0x6bc), p1, 0x80);
    return 0;
}

s32 AudioXmlParser_OnAttributeValue(void) {
    return 0;
}

s32 AudioXmlParser_IsElementAttribute(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)(...))AudioUtil_StrCmp)(p1, ((s32)((u8 *)p0 + 0x8c) + ((*(u32 *)((u8 *)p0 + 0x84) - 0x1) << 7)));
    if (t0 == 0) {
        s32 t1 = ((s32 (*)(...))AudioUtil_StrCmp)(p2, ((u8 *)p0 + 0x6bc));
        if (t1 == 0) {
            return 1;
        }
    }
    return 0;
}

s32 AudioXmlParser_IsElement(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)(...))AudioUtil_StrCmp)(p1, ((s32)((u8 *)p0 + 0x8c) + ((*(u32 *)((u8 *)p0 + 0x84) - 0x1) << 7)), ((u8 *)p0 + 0x8c));
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

s32 AudioXmlParser_IsAttribute(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)(...))AudioUtil_StrCmp)(p1, ((u8 *)p0 + 0x6bc), p0);
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

