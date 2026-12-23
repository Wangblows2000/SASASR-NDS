#include <nitro/types.h>
#include "libs/NitroWiFi/ssl/ssl.h"
#include "game/Main/MainLoop.h"
#include "game/Network/WfcLink.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/rand.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/init/crt0.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroSDK/rtc/convert.h"
#include "libs/NitroSDK/rtc/external.h"
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/NitroWiFi/ssl/biginteger.h"
#include "libs/NitroWiFi/ssl/ssl_md5.h"
#include "libs/NitroWiFi/ssl/rca4.h"
#include "libs/NitroWiFi/ssl/ssl_sha1.h"
#include "libs/Runtime/cplus/exception_frame.h"

typedef struct UnkList_020bec14 UnkList_020bec14;
typedef struct UnkNode_020bec14 UnkNode_020bec14;
typedef struct UnkStruct_020be4ac_Ssl UnkStruct_020be4ac_Ssl;
typedef struct UnkStruct_020be5c4_Ssl UnkStruct_020be5c4_Ssl;
typedef struct UnkStruct_RTCTime UnkStruct_RTCTime;

struct UnkNode_020bec14 {
    u8 pad0[0x68];
    struct UnkNode_020bec14 *next;
    u8 pad6c[0xa4 - 0x6c];
    CPSSoc *conn;
};

struct UnkList_020bec14 {
    u8 pad0[8];
    UnkNode_020bec14 *head;
};

struct UnkStruct_RTCTime { u32 hour; u32 minute; u32 second; };

struct UnkStruct_020be4ac_Ssl {
    u8 pad0[0x30];
    u8 has_sess;     /* 0x030 */
    u8 pad31[3];
    u8 crand[0x20];  /* 0x034 */
    u8 pad54[0x20];
    u8 sessid[0x20]; /* 0x074 */
    u8 pad94[0x455 - 0x94];
    u8 state;        /* 0x455 */
};

struct UnkStruct_020be5c4_Ssl {
    u8 pre[0x30];     /* 0x000 */
    u8 pad30[0x455 - 0x30];
    u8 state;         /* 0x455 */
    u8 pad456[0x494 - 0x456];
    u8 mod[0x100];    /* 0x494 */
    s32 modlen;       /* 0x594 */
    u8 exp[8];        /* 0x598 */
    s32 explen;       /* 0x5a0 */
    u8 pad5a4[8];
    u8 flag5ac;       /* 0x5ac */
};

#pragma thumb on

void find_session_from_id(W41DnsQuery *q) {
    s32 en = OS_DisableInterrupts();
    s32 i;
    CPSSslSession *e;
    q->found = 0;
    for (i = 0; i < 4; i++) {
        e = &session[i];
        if (e->isValid != 0 && e->ip == 0 && e->port == 0 && memcmp(((char *)&e->sessionId), q->name, 0x20) == 0) {
            MI_CpuCopy8(e->masterSecret, q, 0x30);
            q->found = 1;
            break;
        }
    }
    OS_RestoreInterrupts(en);
}

void find_session_from_IP(W41DnsQuery *q, u32 ip, u16 port) {
    s32 en = OS_DisableInterrupts();
    s32 i;
    CPSSslSession *e;
    q->found = 0;
    for (i = 0; i < 4; i++) {
        e = &session[i];
        if (e->isValid != 0 && e->ip == ip && e->port == port) {
            MI_CpuCopy8(e, q->name, 0x20);
            MI_CpuCopy8(e->masterSecret, q, 0x30);
            e->time = (u32)(OS_GetTick() >> 16);
            q->found = 1;
            break;
        }
    }
    OS_RestoreInterrupts(en);
}

void cache_session(W41DnsQuery *q, u32 ip, u16 port) {
    s32 en = OS_DisableInterrupts();
    u32 now = (u32)(OS_GetTick() >> 16);
    CPSSslSession *best;
    s32 i;
    CPSSslSession *e;
    u32 maxage;
    best = session;
    maxage = 0;
    for (i = 0; i < 4; i++) {
        e = &session[i];
        if (e->isValid != 0 && ip != 0 && ip == e->ip && port != 0 && port == e->port) {
            best = e;
            break;
        }
        if (maxage != (u32)-1) {
            if (e->isValid == 0) {
                maxage = (u32)-1;
                best = e;
            } else if (now - e->time > maxage) {
                maxage = now - e->time;
                best = e;
            }
        }
    }
    MI_CpuCopy8(q->name, best, 0x20);
    MI_CpuCopy8(q, best->masterSecret, 0x30);
    best->time = now;
    best->isValid = 1;
    best->ip = ip;
    best->port = port;
    OS_RestoreInterrupts(en);
}

void purge_session(W41DnsQuery *q) {
    s32 en;
    s32 i;
    s32 off;
    CPSSslSession *tab;
    en = OS_DisableInterrupts();
    tab = session;
    for (i = 0; i < 4; i++) {
        off = i * sizeof(CPSSslSession);
        if (((CPSSslSession *)((u8 *)tab + off))->isValid != 0 && memcmp(((char *)&((CPSSslSession *)((u8 *)tab + off))->sessionId), q->name, 0x20) == 0) {
            ((CPSSslSession *)((u8 *)tab + off))->isValid = 0;
            break;
        }
    }
    OS_RestoreInterrupts(en);
}

u32 date2sec(void) {
    AossRc4 date;
    UnkStruct_RTCTime time;
    RTC_GetDate((s32)&date);
    RTC_GetTime((s32)&time);
    return RTC_ConvertDateTimeToSecond(&date, &time) + 0x386d4380;
}

s32 CPS_GetSslHandshakePriority(void) {
    return *(u32 *)((u8 *)pairlist + 0x4);
}

void CPS_SetSslHandshakePriority(s32 p0) {
    *(u32 *)((u8 *)pairlist + 0x4) = p0;
}

s32 enter_computebound(void) {
    if ((u32)*(u32 *)((u8 *)pairlist + 0x4) < (u32)0x20) {
        s32 t0 = *(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4);
        s32 t1 = OS_GetThreadPriority((u8 *)*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4));
        OS_SetThreadPriority((W49Thread_OS_SetThreadPriority *)t0, *(u32 *)((u8 *)pairlist + 0x4));
        return t1;
    }
    return -1;
}

void exit_computebound(s32 p0) {
    if ((u32)(s32)p0 < (u32)0x20) {
        OS_SetThreadPriority((W49Thread_OS_SetThreadPriority *)*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4), p0);
    }
}

void CPS_SetRootCa(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0xc);
        if (t1 != 0) {
            *(u32 *)((u8 *)t1 + 0x814) = p0;
            *(u32 *)((u8 *)t1 + 0x818) = p1;
        }
    }
}

CPSCaInfo *get_rootCA(UnkStruct_020bcaf8 *o, const char *name) {
    CPSCaInfo **arr;
    s32 i;
    s32 n;
    CPSCaInfo *e;
    i = 0;
    n = o->n;
    if (i < n) {
        arr = o->arr;
        do {
            e = arr[i];
            if (strcmp(e->name, name) == 0) return e;
            i++;
        } while (i < n);
    }
    return 0;
}

s32 cert_item_len(u8 **pp) {
    u8 *p = *pp;
    u32 len = *p++;
    u32 n;
    if (len & 0x80) {
        n = len & 0x7f;
        len = 0;
        while (n-- != 0) {
            if (len & 0xff000000) return -1;
            len = (len << 8) + *p++;
        }
    }
    *pp = p;
    return len;
}

void make_dn(char *dst, const char *src, s32 n) {
    char *start = dst;
    if (*dst != 0) {
        do {
            dst++;
        } while (*dst != 0);
        if (dst - start >= 0xff) return;
        *dst++ = ',';
        *dst++ = ' ';
    }
    while (n-- != 0 && dst - start < 0xff) {
        *dst++ = *src++;
    }
    *dst = 0;
}

#define W41_D2(p) ((p)[0] * 10 + (p)[1] - 0x210)

u32 parse_time(u8 *s, s32 type) {
    u32 y = W41_D2(s);
    s += 2;
    if (type == 0x17) {
        if (y < 50) {
            y += 2000;
        } else {
            y += 1900;
        }
    } else {
        y = y * 100 + W41_D2(s);
        s += 2;
    }
    return (y << 16) + (W41_D2(s) << 8) + W41_D2(s + 2);
}

s32 cert_item(UnkStruct_020bcc2c *c, u8 **pp, s32 depth, s32 idx, s32 mode) {
    u8 *p;
    u32 tag;
    s32 len;
    s32 i;
    u8 *end;
    u32 t;
    u8 *q;
    const char *s;

    p = *pp;
    tag = *p++;
    len = cert_item_len(&p);
    if (len < 0 || len > 0x7d0) return 1;
    switch (tag & 0x1f) {
    case 2:
        if (c->key) {
            if (idx == 0) {
                while (*p == 0) {
                    p++;
                    len--;
                }
                switch (mode) {
                case 0:
                    if (len <= 0x100) {
                        MI_CpuCopy8(p, c->mod, len);
                        c->modlen = len;
                    }
                    break;
                case 2:
                    c->modlen2 = len;
                    c->mod2 = p;
                    break;
                }
            } else if (idx == 1) {
                while (*p == 0) {
                    p++;
                    len--;
                }
                switch (mode) {
                case 0:
                    if (len <= 8) {
                        MI_CpuCopy8(p, c->exp, len);
                        c->explen = len;
                    }
                    break;
                case 2:
                    c->explen2 = len;
                    c->exp2 = p;
                    break;
                }
            }
        }
        p += len;
        break;
    case 3:
        if (depth == 1 && mode != 2) {
            c->sig = p + 1;
            c->siglen = len - 1;
        }
        if (c->key) {
            p++;
            if (cert_item(c, &p, depth, 0, mode)) return 1;
            c->key = 0;
        } else {
            p += len;
        }
        break;
    case 6:
        q = p;
        for (i = 0; i < 6; i++) {
            s = object[i];
            if (memcmp(q, s, strlen(s)) == 0) {
                switch (i) {
                case 1:
                case 2:
                    if (mode == 0) c->keyalg = i;
                    c->key = i;
                    break;
                case 3:
                case 4:
                    if (mode != 2) c->sigalg = i;
                    break;
                case 5:
                    if (mode != 2) c->attr = i;
                    break;
                }
                break;
            }
        }
        p += len;
        break;
    case 12:
    case 19:
    case 20:
    case 22:
        if (mode != 2) {
            if (c->subj) {
                make_dn(c->subject, (const char *)p, len);
                if (c->attr == 5 && len <= 0x4f) {
                    MI_CpuCopy8(p, c->cn, len);
                    c->cn[len] = 0;
                }
            } else {
                make_dn(c->issuer, (const char *)p, len);
            }
        }
        c->attr = 0;
        p += len;
        break;
    case 23:
    case 24:
        if (mode != 2) {
            t = parse_time(p, tag & 0x1f);
            if (idx == 0) {
                if (c->now >= t) c->valid = 1;
            } else {
                if (c->now > t) c->valid = 0;
            }
        }
        p += len;
        c->subj = 1;
        break;
    case 16:
        if (depth == 0 && idx == 0 && mode != 2) c->tbs = p;
        end = p + len;
        for (i = 0; p < end; ) {
            if (cert_item(c, &p, depth + 1, i++, mode)) return 1;
        }
        if (depth == 1 && idx == 0 && mode != 2) c->tbsend = p;
        break;
    case 17:
        end = p + len;
        while (p < end) {
            if (cert_item(c, &p, depth + 1, 0, mode)) return 1;
        }
        break;
    default:
        if (tag == 0xa0) {
            end = p + len;
            while (p < end) {
                if (cert_item(c, &p, depth + 1, 0, mode)) return 1;
            }
        } else {
            p += len;
        }
        break;
    }
    *pp = p;
    return 0;
}

s32 validate_signature(UnkStruct_020bcf6c *ssl, CPSCaInfo *k) {
    u16 *buf;
    u16 *a;
    u16 *b;
    u16 *c;
    s32 n;
    s32 t;
    s32 ret;
    s32 i;
    s32 j;
    u8 *p;
    if (ssl->sig == 0 || ssl->siglen == 0 || k->exponent == 0 || k->exponentLength == 0 || k->modulus == 0 || k->modulusLength == 0) return 2;
    n = k->modulusLength * 2 / 2;
    buf = CPSiAlloc(n * 8);
    if (buf == 0) return 2;
    a = buf + n;
    b = a + n;
    c = b + n;
    CPSi_big_from_char(a, ssl->sig, ssl->siglen, n);
    CPSi_big_from_char(b, k->exponent, k->exponentLength, n);
    CPSi_big_from_char(c, k->modulus, k->modulusLength, n);
    t = enter_computebound();
    CPSi_big_power(buf, a, b, n, c);
    exit_computebound(t);
    p = (u8 *)a;
    ((void (*)(u8 *, const u16 *, s32, s32))CPSi_char_from_big)(p, buf, k->modulusLength, n);
    ret = 0;
    if (p[0] != 0 || p[1] != 1) {
        ret = 2;
    } else {
        for (i = 2; i < k->modulusLength; i++) {
            if (p[i] != 0xff) break;
        }
        j = i + 1;
        if (j >= k->modulusLength || p[i] != 0 || p[j] != 0x30 ||
            memcmp(ssl->digest, p + k->modulusLength - ssl->digestlen, ssl->digestlen) != 0) {
            ret = 2;
        }
    }
    CPSiFree(buf);
    return ret;
}

u32 auth_cert(W41Ssl *s) {
    u32 flag;
    void *e;
    u8 *h;
    if (s->noverify != 0) {
        flag = 0;
    } else {
        flag = 0x8000;
    }
    if (s->certidx == -1) return flag | 4;
    switch (s->certtype) {
    case 3:
        h = s->md5;
        CPSi_md5_init(h);
        CPSi_md5_calc((CPSMd5Ctx *)h, s->certstart, s->certend - s->certstart);
        CPSi_md5_result((CPSMd5Ctx *)h, s->digest);
        s->digestlen = 0x10;
        break;
    case 4:
        h = s->sha;
        CPSi_sha1_init(h);
        CPSi_sha1_calc((CPSSha1Ctx *)h, s->certstart, s->certend - s->certstart);
        CPSi_sha1_result((CPSSha1Ctx *)h, s->digest);
        s->digestlen = 0x14;
        break;
    default:
        return flag | 3;
    }
    e = get_rootCA((UnkStruct_020bcaf8 *)s, s->name);
    if (e == 0) return flag | 1;
    return validate_signature((UnkStruct_020bcf6c *)s, e) | flag;
}

s32 chars_till_end(const s8 *s) {
    const s8 *start = s;
    while (*s != '.' && *s != 0) {
        s++;
    }
    return s - start;
}

BOOL compare_fqdn(const char *s, const char *pat) {
    char pc;
    char sc;
    s32 ls;
    s32 lp;
    do {
        while (pc = *pat++, sc = *s++, sc == pc) {
            if (sc == 0) return FALSE;
        }
        if (pc != '*') return TRUE;
        s--;
        ls = chars_till_end(s);
        lp = chars_till_end(pat);
        if (lp > ls) return TRUE;
        s += ls - lp;
    } while (1);
}

void rcv_certificate(UnkStruct_020bd1b0 *s, u8 *p) {
    AossRc4 date;
    u8 *q;
    u8 k;
    u32 total;
    u32 len;
    u32 r;
    s32 i;
    s32 mode;

    total = (((p[0] << 8) + p[1]) << 8) + p[2];
    p += 3;
    s->certidx = -1;
    RTC_GetDate((s32)&date);
    s->now = (u32)(((date.i + 2000) << 16) + (date.j << 8) + date.state);
    mode = 0;
    s->subject[0] = 0;
    s->explen = 0;
    s->modlen = 0;
    i = 0;
    for (;;) {
        len = (((p[0] << 8) + p[1]) << 8) + p[2];
        p += 3;
        total -= len + 3;
        s->certtype = -1;
        s->haskey = 0;
        s->subj = 0;
        s->valid = 0;
        s->subject[0] = 0;
        s->issuer[0] = 0;
        s->cn[0] = 0;
        s->certp = p;
        s->certlen = len;
        if (cert_item((UnkStruct_020bcc2c *)s, &p, 0, 0, mode) != 0 || s->modlen < 0x33 || s->explen == 0) {
            s->state = 9;
            return;
        }
        r = auth_cert((W41Ssl *)s);
        if (i == 0 && s->host != 0 && compare_fqdn((const char *)s->host, s->cn)) r |= 0x4000;
        k = r;
        if (k == 1 && total != 0) {
            q = p + 3;
            s->haskey = 0;
            if (cert_item((UnkStruct_020bcc2c *)s, &q, 0, 0, 2) != 0) {
                s->state = 9;
                return;
            }
            r = (r & ~0xff) | validate_signature((UnkStruct_020bcf6c *)s, (CPSCaInfo *)s->key);
        }
        if (s->cb != 0) r = s->cb(r, s, i);
        i++;
        if (k == 0 || r != 0 || total == 0) break;
        mode = 1;
    }
    if (r == 0) {
        s->state = 3;
    } else {
        s->state = 9;
    }
}

void rcv_server_hello(W41Ssl *s, u8 *m) {
    u32 len;
    u8 had;
    MI_CpuCopy8(m + 2, s->srand, 0x20);
    m += 0x22;
    len = *m++;
    had = s->has_sess;
    if (had != 0 && len == 0x20 && memcmp(s->sessid, m, 0x20) == 0) {
        s->resumed = 1;
    } else {
        if (had != 0) purge_session((W41DnsQuery *)s);
        if (len == 0) {
            s->has_sess = 0;
        } else {
            MI_CpuCopy8(m, s->sessid, 0x20);
            s->has_sess = 1;
        }
        s->resumed = 0;
    }
    m += len;
    s->cipher = (m[0] << 8) + m[1];
    switch (*(volatile u16 *)&s->cipher) {
    default:
        s->state = 9;
        break;
    case 4:
    case 5:
        s->state = 2;
        break;
    }
}

BOOL has_method(u8 *p, s32 n, s32 w, u32 id) {
    s32 i;
    u32 v;
    for (i = 0; i < n; i++) {
        v = (p[0] << 8) + p[1];
        if (w == 3) v = (v << 8) + p[2];
        if (v == id) return TRUE;
        p += w;
    }
    return FALSE;
}

u16 select_method(u8 *p, s32 n, s32 w) {
    u32 i;
    for (i = 0; i < 2; i++) {
        if (has_method(p, n, w, ((u16 *)pairlist)[i])) return ((u16 *)pairlist)[i];
    }
    return 0;
}

s32 version_ok(s32 p0) {
    if ((s32)p0 == 3) {
        return 1;
    }
    return 0;
}

void client_hello_v2(u8 *ctx, u8 *p) {
    s32 hi, lo, a, n, off;
    u16 r;
    if (!((BOOL (*)(u8, u8))version_ok)(p[0], p[1]))
        return;
    hi = p[2] << 8;
    lo = p[3];
    r = ((s32 (*)(u8 *, s32, s32))select_method)(p + 8, (hi + lo) / 3, 3);
    if (r == 0)
        return;
    *(u16 *)(ctx + 0x32) = r;
    a = (p[4] << 8) + p[5];
    n = (p[6] << 8) + p[7];
    ctx[0x30] = 0;
    off = hi + lo + 8; off += a;
    if (n >= 0x20) {
        MI_CpuCopy8(p + off, ctx + 0x34, 0x20);
    } else {
        MI_CpuFill8(ctx + 0x34, 0, 0x20 - n);
        MI_CpuCopy8(p + off, ctx + 0x54 - n, n);
    }
    ctx[0x455] = 1;
}

void client_hello(u8 *ctx, u8 *p) {
    s32 len;
    s32 sz;
    u16 r;
    if (!((BOOL (*)(u8, u8))version_ok)(p[0], p[1]))
        return;
    sz = 0x20;
    MI_CpuCopy8(p + 2, ctx + 0x34, sz);
    len = p[0x22];
    p = p + 0x23;
    if (len != sz) {
        ctx[0x30] = 0;
    } else {
        MI_CpuCopy8(p, ctx + 0x74, sz);
        find_session_from_id((W41DnsQuery *)ctx);
    }
    p += len;
    r = ((s32 (*)(u8 *, s32, s32))select_method)(p + 2, ((p[0] << 8) + p[1]) / 2, 2);
    *(u16 *)(ctx + 0x32) = r;
    if (r != 0)
        ctx[0x455] = 1;
}

void decrypt_premaster_secret(u8 *out, const u8 *in, CPSRsaPrivateKey *k) {
    s32 t;
    u16 *p2;
    u16 *p3;
    u16 *p4;
    u16 *p5;
    u16 *p6;
    u16 *p7;
    u16 *buf;
    u16 *p1;
    s32 n;
    if (k == 0 || k->modulusLength == 0) return;
    n = k->modulusLength * 2 / 2 + 1;
    buf = CPSiAlloc(n * 0x14);
    if (buf == 0) return;
    p1 = buf + n;
    p2 = p1 + n;
    p3 = p2 + n;
    p4 = p3 + n;
    p5 = p4 + n;
    p6 = p5 + n;
    p7 = p6 + n;
    CPSi_big_from_char(buf, in, k->modulusLength, n);
    CPSi_big_from_char(p1, k->exponentP, k->exponentPLength, n);
    CPSi_big_from_char(p5, k->primeP, k->primePLength, n);
    t = enter_computebound();
    CPSi_big_montpower(p3, buf, p1, n, p5);
    CPSi_big_from_char(p1, k->exponentQ, k->exponentQLength, n);
    CPSi_big_from_char(p5, k->primeQ, k->primeQLength, n);
    CPSi_big_montpower(p4, buf, p1, n, p5);
    exit_computebound(t);
    CPSi_big_sub(buf, p3, p4, n);
    CPSi_big_from_char(p1, k->coefficient, k->coefficientLength, n);
    CPSi_big_mult(p2, buf, p1, n);
    CPSi_big_from_char(p1, k->primeQ, k->primeQLength, n);
    CPSi_big_mult(buf, p2, p1, n);
    CPSi_big_add(p2, buf, p4, n);
    CPSi_big_from_char(p1, k->modulus, k->modulusLength, n);
    if (CPSi_big_sign((s32)p2, n) < 0) {
        CPSi_big_negate(p2, n);
        CPSi_big_div(0, p2, p1, p6, n, p7);
        CPSi_big_sub(p6, p1, p6, n);
    } else {
        CPSi_big_div(0, p2, p1, p6, n, p7);
    }
    ((void (*)(u8 *, const u16 *, s32, s32))CPSi_char_from_big)(out, p6, 0x30, n);
    CPSiFree(buf);
}

void create_ms_sub(void *out, const char *label, u8 *ctx) {
    u8 buf[0x14];
    u8 *h = ctx + 0x348;
    CPSi_sha1_init(h);
    CPSi_sha1_calc((CPSSha1Ctx *)h, label, strlen(label));
    CPSi_sha1_calc((CPSSha1Ctx *)h, ctx, 0x30);
    CPSi_sha1_calc((CPSSha1Ctx *)h, ctx + 0x34, 0x40);
    CPSi_sha1_result((CPSSha1Ctx *)h, buf);
    h = ctx + 0x3fc;
    CPSi_md5_init(h);
    CPSi_md5_calc((CPSMd5Ctx *)h, ctx, 0x30);
    CPSi_md5_calc((CPSMd5Ctx *)h, buf, 0x14);
    CPSi_md5_result((CPSMd5Ctx *)h, out);
}

void create_master_secret(u8 *ctx) {
    u8 buf[0x30];
    create_ms_sub(buf, data_021137c0, ctx);
    create_ms_sub(buf + 0x10, data_021137c4, ctx);
    create_ms_sub(buf + 0x20, data_021137c8, ctx);
    MI_CpuCopy8(buf, ctx, 0x30);
}

void create_key_block(UnkSsl_020bd7e4 *c) {
    u8 buf[0x18];
    int i;
    int maclen;
    int keylen;
    int total;
    int ivlen;
    int j;
    int n;
    u8 *sha;
    switch (c->cipher) {
    case 4:
        maclen = 0x10;
        keylen = 0x10;
        ivlen = 0;
        break;
    case 5:
        maclen = 0x14;
        keylen = 0x10;
        ivlen = 0;
        break;
    }
    total = (maclen + keylen + ivlen) * 2;
    i = 0;
    if (i * 16 < total) {
        do {
            sha = c->sha;
            CPSi_sha1_init(sha);
            buf[0] = 'A' + i;
            n = i + 1;
            for (j = 0; j < n; j++)
                CPSi_sha1_calc((CPSSha1Ctx *)sha, buf, 1);
            CPSi_sha1_calc((CPSSha1Ctx *)sha, c->master, 0x30);
            CPSi_sha1_calc((CPSSha1Ctx *)sha, c->srand, 0x20);
            CPSi_sha1_calc((CPSSha1Ctx *)sha, c->crand, 0x20);
            CPSi_sha1_result((CPSSha1Ctx *)sha, buf + 1);
            sha = c->md5;
            CPSi_md5_init(sha);
            CPSi_md5_calc((CPSMd5Ctx *)sha, c->master, 0x30);
            CPSi_md5_calc((CPSMd5Ctx *)sha, buf + 1, 0x14);
            CPSi_md5_result((CPSMd5Ctx *)sha, c->keys + i * 16);
        } while (++i * 16 < total);
    }
    if (c->side) {
        c->rmac = c->keys;
        c->rkey = c->keys + maclen * 2;
        c->wmac = c->keys + maclen;
        c->wkey = c->wmac + maclen + keylen;
    } else {
        c->wmac = c->keys;
        c->wkey = c->keys + maclen * 2;
        c->rmac = c->keys + maclen;
        c->rkey = c->rmac + maclen + keylen;
    }
    CPSi_rc4_init((CPSRc4Ctx *)c->rrc4, c->rkey, 0x10);
    CPSi_rc4_init((CPSRc4Ctx *)c->wrc4, c->wkey, 0x10);
}

void rcv_client_key_exchange(s32 p0, s32 p1) {
    decrypt_premaster_secret((u8 *)p0, (const u8 *)p1, (CPSRsaPrivateKey *)*(u32 *)((u8 *)p0 + 0x81c));
    create_master_secret((u8 *)p0);
    cache_session((W41DnsQuery *)p0, 0, 0);
    create_key_block((UnkSsl_020bd7e4 *)p0);
    *(u8 *)((u8 *)p0 + 0x455) = 5;
}

void finished_md5(UnkStruct_020bd98c *ctx, u8 *out, u8 flag) {
    u8 pad[0x30];
    UnkHash_020bd98c *h = &ctx->h;
    if ((ctx->h.side ^ flag) != 0)
        CPSi_md5_calc((CPSMd5Ctx *)h->md5, data_021137cc, 4);
    else
        CPSi_md5_calc((CPSMd5Ctx *)h->md5, data_021137d4, 4);
    CPSi_md5_calc((CPSMd5Ctx *)h->md5, ctx->secret, 0x30);
    MI_CpuFill8(pad, 0x36, 0x30);
    CPSi_md5_calc((CPSMd5Ctx *)h->md5, pad, 0x30);
    CPSi_md5_result((CPSMd5Ctx *)h->md5, out);
    CPSi_md5_init(h->md5);
    CPSi_md5_calc((CPSMd5Ctx *)h->md5, ctx->secret, 0x30);
    MI_CpuFill8(pad, 0x5c, 0x30);
    CPSi_md5_calc((CPSMd5Ctx *)h->md5, pad, 0x30);
    CPSi_md5_calc((CPSMd5Ctx *)h->md5, out, 0x10);
    CPSi_md5_result((CPSMd5Ctx *)h->md5, out);
}

void finished_sha1(UnkStruct_020bda1c *ctx, u8 *out, u8 flag) {
    u8 pad[0x28];
    u8 *h = ctx->sha;
    if ((ctx->side ^ flag) != 0)
        CPSi_sha1_calc((CPSSha1Ctx *)h, data_021137cc, 4);
    else
        CPSi_sha1_calc((CPSSha1Ctx *)h, data_021137d4, 4);
    CPSi_sha1_calc((CPSSha1Ctx *)h, ctx->secret, 0x30);
    MI_CpuFill8(pad, 0x36, 0x28);
    CPSi_sha1_calc((CPSSha1Ctx *)h, pad, 0x28);
    CPSi_sha1_result((CPSSha1Ctx *)h, out);
    CPSi_sha1_init(h);
    CPSi_sha1_calc((CPSSha1Ctx *)h, ctx->secret, 0x30);
    MI_CpuFill8(pad, 0x5c, 0x28);
    CPSi_sha1_calc((CPSSha1Ctx *)h, pad, 0x28);
    CPSi_sha1_calc((CPSSha1Ctx *)h, out, 0x14);
    CPSi_sha1_result((CPSSha1Ctx *)h, out);
}

void rcv_finished(UnkStruct_020bdab0 *ctx, u8 *mac) {
    u8 buf[0x14];
    u8 side;
    MI_CpuCopy8(ctx->md5, ctx->md5Bak, 0x58);
    side = 1;
    finished_md5((UnkStruct_020bd98c *)ctx, buf, side);
    MI_CpuCopy8(ctx->md5Bak, ctx->md5, 0x58);
    if (memcmp(mac, buf, 0x10) != 0) {
        ctx->state = 9;
        return;
    }
    MI_CpuCopy8(ctx->sha, ctx->shaBak, 0x5c);
    finished_sha1((UnkStruct_020bda1c *)ctx, buf, side);
    MI_CpuCopy8(ctx->shaBak, ctx->sha, 0x5c);
    mac += 0x10;
    if (memcmp(mac, buf, 0x14) != 0) {
        ctx->state = 9;
        return;
    }
    ctx->state = 6;
}

void add1_be8(u8 *end) {
    u32 i = 8;
    do {
        u8 v;
        end--;
        v = *end + 1;
        *end = v;
        if (v != 0) {
            break;
        }
    } while (--i != 0);
}

s32 decrypt(s32 p0, s32 p1, s32 p2) {
    ((s32 (*)())CPSi_rc4_crypt)(((u8 *)p0 + 0x1e0), p1, p2, 0x1e0);
    return (s32)p2;
}

s32 make_plaintext(UnkStruct_020bdb7c *s, u8 *rec) {
    u8 mac[0x14];
    u8 pad[0x30];
    u32 maclen;
    s32 len;

    len = decrypt((s32)s, (s32)(rec + 5), (rec[3] << 8) + rec[4]);
    switch (s->cipher) {
    case 4:
        len -= 0x10;
        rec[3] = len >> 8;
        rec[4] = len;
        maclen = 0x10;
        CPSi_md5_init(s->md5);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, s->macsecret, maclen);
        MI_CpuFill8(pad, 0x36, 0x30);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, pad, 0x30);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, s->seq, 8);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, rec, 1);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, rec + 3, len + 2);
        CPSi_md5_result((CPSMd5Ctx *)s->md5, mac);
        maclen = 0x10;
        CPSi_md5_init(s->md5);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, s->macsecret, 0x10);
        MI_CpuFill8(pad, 0x5c, 0x30);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, pad, 0x30);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, mac, 0x10);
        CPSi_md5_result((CPSMd5Ctx *)s->md5, mac);
        break;
    case 5:
        len -= 0x14;
        rec[3] = len >> 8;
        rec[4] = len;
        maclen = 0x14;
        CPSi_sha1_init(s->sha);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, s->macsecret, maclen);
        MI_CpuFill8(pad, 0x36, 0x28);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, pad, 0x28);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, s->seq, 8);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, rec, 1);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, rec + 3, len + 2);
        CPSi_sha1_result((CPSSha1Ctx *)s->sha, mac);
        maclen = 0x14;
        CPSi_sha1_init(s->sha);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, s->macsecret, 0x14);
        MI_CpuFill8(pad, 0x5c, 0x28);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, pad, 0x28);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, mac, 0x14);
        CPSi_sha1_result((CPSSha1Ctx *)s->sha, mac);
        break;
    }
    if (memcmp(rec + 5 + len, mac, maclen) != 0) s->state = 9;
    add1_be8(s->seq2);
    return len + 5;
}

s32 make_ciphertext(UnkStruct_020bdd04 *s, u8 *rec) {
    u8 pad[0x30];
    s32 len;
    u8 *p;

    len = (rec[3] << 8) + rec[4];
    p = rec + 5;
    switch (s->cipher) {
    case 4:
        CPSi_md5_init(s->md5);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, s->macsecret, 0x10);
        MI_CpuFill8(pad, 0x36, 0x30);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, pad, 0x30);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, s->seq, 8);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, rec, 1);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, rec + 3, len + 2);
        CPSi_md5_result((CPSMd5Ctx *)s->md5, p + len);
        CPSi_md5_init(s->md5);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, s->macsecret, 0x10);
        MI_CpuFill8(pad, 0x5c, 0x30);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, pad, 0x30);
        CPSi_md5_calc((CPSMd5Ctx *)s->md5, p + len, 0x10);
        CPSi_md5_result((CPSMd5Ctx *)s->md5, p + len);
        len += 0x10;
        break;
    case 5:
        CPSi_sha1_init(s->sha);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, s->macsecret, 0x14);
        MI_CpuFill8(pad, 0x36, 0x28);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, pad, 0x28);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, s->seq, 8);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, rec, 1);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, rec + 3, len + 2);
        CPSi_sha1_result((CPSSha1Ctx *)s->sha, p + len);
        CPSi_sha1_init(s->sha);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, s->macsecret, 0x14);
        MI_CpuFill8(pad, 0x5c, 0x28);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, pad, 0x28);
        CPSi_sha1_calc((CPSSha1Ctx *)s->sha, p + len, 0x14);
        CPSi_sha1_result((CPSSha1Ctx *)s->sha, p + len);
        len += 0x14;
        break;
    }
    rec[3] = len >> 8;
    rec[4] = len;
    CPSi_rc4_crypt((CPSRc4Ctx *)s->rc4, rec + 5, len);
    add1_be8(s->seq2);
    return len + 5;
}

s32 tcp_read_raw_nbytes(u8 *dst, s32 len, void *s) {
    u32 n;
    void *p;
    do {
        p = CPSi_TcpReadRaw(&n, s);
        if (n == 0)
            return -1;
        if (n > len)
            n = len;
        MI_CpuCopy8(p, dst, n);
        CPSi_SocConsumeRaw(n, s);
        len -= n;
        dst += n;
    } while (len > 0);
    return 0;
}

void update_digest(s32 p0, s32 p1, s32 p2) {
    ((s32 (*)())CPSi_sha1_calc)(((u8 *)p0 + 0x2ec));
    CPSi_md5_calc((CPSMd5Ctx *)((u8 *)p0 + 0x3a4), (const u8 *)p1, p2);
}

#pragma opt_propagation off

static inline u32 Add_020bdf28(u32 a, u32 b) {
    return a + b;
}

void parse_record_in_buf(UnkStruct_020bdf28 *s, u8 *rec) {
    u32 n;
    u8 state;
    u32 type;
    u32 len;
    u8 *p;
    s32 hlen;
    s32 htype;

    state = s->state;
    if (state == 9) {
        CPSiFree(rec);
        return;
    }
    type = rec[0];
    len = (rec[3] << 8) + rec[4] + 5;
    if (s->rkey != 0) {
        if (((state == 7 || state == 8) && type != 0x15) || (type == 0x15 && len > 7)) {
            len = make_plaintext((UnkStruct_020bdb7c *)s, rec);
            state = s->state;
            if (state == 9) {
                CPSiFree(rec);
                return;
            }
        }
    }
    p = rec + 5;
    len -= 5;
    switch (type) {
    case 0x14:
        if (s->rkey == 0) {
            s->state = 9;
            break;
        }
        MI_CpuFill8(s->rseq, 0, 8);
        s->state = 7;
        break;
    case 0x15:
        if (len == 2 && p[0] != 2) break;
        s->state = 9;
        break;
    case 0x16:
        if (len < 4) {
            s->state = 9;
            break;
        }
        do {
            htype = p[0];
            hlen = Add_020bdf28(p[3], Add_020bdf28(p[1] << 16, p[2] << 8));
            if (hlen > len) {
                s->state = 9;
                break;
            }
            p += 4;
            switch (htype) {
            case 1:
                if (s->server && state == 0) {
                    client_hello((u8 *)s, p);
                } else {
                    s->state = 9;
                }
                break;
            case 0x10:
                if (s->server) {
                    rcv_client_key_exchange((s32)s, (s32)p);
                } else {
                    s->state = 9;
                }
                break;
            case 2:
                if (hlen >= 0x26 && !s->server) {
                    rcv_server_hello((W41Ssl *)s, p);
                } else {
                    s->state = 9;
                }
                break;
            case 0xb:
                if (state == 2 && !s->server) {
                    rcv_certificate((UnkStruct_020bd1b0 *)s, p);
                    s->certreq = 0;
                } else {
                    s->state = 9;
                }
                break;
            case 0xd:
                if (state == 3 && !s->server) {
                    s->certreq = 1;
                } else {
                    s->state = 9;
                }
                break;
            case 0xe:
                if (!s->server && state == 3) {
                    s->state = 4;
                } else {
                    s->state = 9;
                }
                break;
            case 0x14:
                rcv_finished((UnkStruct_020bdab0 *)s, p);
                break;
            default:
                s->state = 9;
                break;
            }
            if (s->state != 9) {
                n = hlen + 4;
                update_digest((s32)s, (s32)(p - 4), n);
                p += hlen;
                len -= n;
            }
            if (len == 0) break;
            state = s->state;
        } while (state != 9);
        break;
    case 0x17:
        if (state != 8) {
            s->state = 9;
            break;
        }
        s->rec = rec;
        s->recoff = 5;
        s->reclen = len + 5;
        s->appdata = 1;
        return;
    default:
        s->state = 9;
        break;
    }
    CPSiFree(rec);
}

#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

u8 parse_record(CPSSoc *c) {
    CPSSslConnection *ssl = c->ssl;
    u32 n;
    u8 *p;
    u8 *buf;
    do {
        p = CPSi_TcpReadRaw(&n, c);
        if (n >= 5) goto have;
    } while (n != 0 && c->state != 0);
    { ssl->state = 9; return 9; }
have:
    if (p[0] == 0x80) {
        if (ssl->isServer != 0 && ssl->state == 0) {
            n = p[1];
            CPSi_SocConsumeRaw(2, c);
            buf = CPSiAlloc(n);
            if (buf == 0) { ssl->state = 9; return 9; }
            if (tcp_read_raw_nbytes(buf, n, c) == 0 && buf[0] == 1) {
                client_hello_v2((u8 *)ssl, buf + 1);
            } else {
                ssl->state = 9;
            }
            update_digest((s32)ssl, (s32)buf, n);
            CPSiFree(buf);
        } else {
            ssl->state = 9;
        }
    } else {
        n = (p[3] << 8) + p[4] + 5;
        if (n > 0x4805) { ssl->state = 9; return 9; }
        buf = CPSiAlloc(n);
        if (buf == 0) { ssl->state = 9; return 9; }
        if (tcp_read_raw_nbytes(buf, n, c) != 0) {
            CPSiFree(buf);
            ssl->state = 9;
            return 9;
        }
        parse_record_in_buf((UnkStruct_020bdf28 *)ssl, buf);
    }
    return ssl->state;
}

void set_random(u8 *out, s32 len) {
    u8 sha[0x5c];
    u8 digest[0x14];
    u32 v;
    s32 i;
    s32 j;
    s32 k;
    s32 en;
    u32 c;
    if (!pool_initialized) {
        CPSiRand32ctx.x = CPSiRand32ctx.mul * CPSiRand32ctx.x + CPSiRand32ctx.add;
        v = (u32)(CPSiRand32ctx.x >> 32);
        CPS_SslAddRandomSeed(&v, 4);
    }
    i = 0x14;
    for (j = 0; j < len; i++) {
        if (i == 0x14) {
            CPSi_sha1_init(sha);
            en = OS_DisableInterrupts();
            CPSi_sha1_calc((CPSSha1Ctx *)sha, pool, 0x14);
            ((void (*)(void *, void *))CPSi_sha1_result_prng)(sha, digest);
            c = 1;
            for (k = 0x13; k >= 0; k--) {
                v = pool[k] + digest[k] + c;
                pool[k] = v;
                c = v >> 8;
            }
            OS_RestoreInterrupts(en);
            i = 0;
        }
        if (digest[i] != 0)
            out[j++] = digest[i];
    }
}

void CPS_SslAddRandomSeed(const void *data, u32 n) {
    u8 sha[0x5c];
    s32 en;
    CPSi_sha1_init(sha);
    en = OS_DisableInterrupts();
    CPSi_sha1_calc((CPSSha1Ctx *)sha, pool, 0x14);
    CPSi_sha1_calc((CPSSha1Ctx *)sha, data, n);
    CPSi_sha1_result((CPSSha1Ctx *)sha, pool);
    OS_RestoreInterrupts(en);
    pool_initialized = 1;
}

void send_change_cipher_spec_and_finished(CPSSoc *c) {
    CPSSslConnection *ssl = c->ssl;
    u8 *buf = CPSiAlloc(0x83);
    if (buf == 0) {
        ssl->state = 9;
        return;
    }
    buf[0] = 0x14;
    buf[1] = 3;
    buf[2] = 0;
    buf[3] = 0;
    buf[4] = 1;
    buf[5] = 1;
    MI_CpuFill8(ssl->writeSequence, 0, 8);
    buf[6] = 0x16;
    buf[7] = 3;
    buf[8] = 0;
    buf[9] = 0;
    buf[10] = 0x28;
    buf[11] = 0x14;
    buf[12] = 0;
    buf[13] = 0;
    buf[14] = 0x24;
    MI_CpuCopy8(((u8 *)&ssl->handshakeMd5), ((u8 *)&ssl->md5), 0x58);
    finished_md5((UnkStruct_020bd98c *)ssl, buf + 0xf, 0);
    MI_CpuCopy8(((u8 *)&ssl->md5), ((u8 *)&ssl->handshakeMd5), 0x58);
    MI_CpuCopy8(((u8 *)&ssl->handshakeSha1), ((u8 *)&ssl->sha1), 0x5c);
    finished_sha1((UnkStruct_020bda1c *)ssl, buf + 0x1f, 0);
    MI_CpuCopy8(((u8 *)&ssl->sha1), ((u8 *)&ssl->handshakeSha1), 0x5c);
    update_digest((s32)ssl, (s32)(buf + 0xb), 0x28);
    CPSi_TcpWrite2Raw(buf, make_ciphertext((UnkStruct_020bdd04 *)ssl, buf + 6) + 6, 0, 0, c);
    CPSiFree(buf);
}

void send_client_hello(CPSSoc *c) {
    UnkStruct_020be4ac_Ssl *ssl = (UnkStruct_020be4ac_Ssl *)c->ssl;
    u8 *buf = CPSiAlloc(0x98);
    u8 *p;
    u32 t;
    u32 i;
    s32 len;
    if (buf == 0) {
        ssl->state = 9;
        return;
    }
    p = buf + 9;
    p[0] = 3;
    p[1] = 0;
    t = date2sec();
    ssl->crand[0] = t >> 24;
    ssl->crand[1] = t >> 16;
    ssl->crand[2] = t >> 8;
    ssl->crand[3] = t;
    set_random(ssl->crand + 4, 0x1c);
    MI_CpuCopy8(ssl->crand, p + 2, 0x20);
    find_session_from_IP((W41DnsQuery *)ssl, c->remoteIp, c->remotePort);
    if (ssl->has_sess) {
        p[0x22] = 0x20;
        MI_CpuCopy8(ssl->sessid, p + 0x23, 0x20);
        p += 0x43;
    } else {
        p += 0x22;
        *p++ = 0;
    }
    *p++ = 0;
    *p++ = 4;
    for (i = 0; i < 2; i++) {
        *p++ = ((u16 *)pairlist)[i] >> 8;
        *p++ = *(volatile u16 *)&((u16 *)pairlist)[i];
    }
    *p++ = 1;
    *p++ = 0;
    len = (p - buf) - 5;
    buf[0] = 0x16;
    buf[1] = 3;
    buf[2] = 0;
    buf[3] = len >> 8;
    buf[4] = len;
    buf[5] = 1;
    buf[6] = (len - 4) >> 16;
    buf[7] = (len - 4) >> 8;
    buf[8] = len - 4;
    CPSi_TcpWrite2Raw(buf, len + 5, 0, 0, c);
    update_digest((s32)ssl, (s32)(buf + 5), len);
    CPSiFree(buf);
}

void send_client_key_exchange(CPSSoc *c) {
    UnkStruct_020be5c4_Ssl *ssl = (UnkStruct_020be5c4_Ssl *)c->ssl;
    s32 t;
    u16 *a;
    u16 *b;
    u16 *m;
    u8 *pm;
    u16 *buf;
    u8 *out;
    s32 i;
    u8 *p;
    s32 n;
    s32 h;
    if (ssl->flag5ac) {
        CPSi_TcpWrite2Raw(sNoCertificateAlert_ssl, 7, 0, 0, c);
    }
    ssl->pre[0] = 3;
    ssl->pre[1] = 0;
    set_random(ssl->pre + 2, 0x2e);
    n = ssl->modlen;
    h = n * 2 / 2;
    pm = CPSiAlloc(n);
    if (pm == 0) {
        ssl->state = 9;
        return;
    }
    pm[0] = 0;
    pm[1] = 2;
    set_random(pm + 2, n - 0x33);
    pm[(u32)(n - 0x31)] = 0;
    MI_CpuCopy8(ssl, pm + n - 0x30, 0x30);
    buf = CPSiAlloc(h * 8);
    if (buf == 0) {
        CPSiFree(pm);
        ssl->state = 9;
        return;
    }
    a = buf + h;
    b = a + h;
    m = b + h;
    CPSi_big_from_char(a, pm, n, h);
    CPSi_big_from_char(b, ssl->exp, ssl->explen, h);
    CPSi_big_from_char(m, ssl->mod, n, h);
    t = enter_computebound();
    CPSi_big_power(buf, a, b, h, m);
    exit_computebound(t);
    out = CPSiAlloc(n + 0x49);
    if (out == 0) {
        CPSiFree(pm);
        CPSiFree(buf);
        ssl->state = 9;
        return;
    }
    out[0] = 0x16;
    out[1] = 3;
    out[2] = 0;
    out[3] = (n + 4) >> 8;
    out[4] = n + 4;
    out[5] = 0x10;
    out[6] = n >> 16;
    out[7] = n >> 8;
    out[8] = n;
    p = out + 9;
    if (n & 1) {
        *p++ = buf[n / 2];
    }
    for (i = n / 2 - 1; i >= 0; i--) {
        *p++ = buf[i] >> 8;
        *p++ = buf[i];
    }
    CPSi_TcpWrite2Raw(out, n + 9, 0, 0, c);
    update_digest((s32)ssl, (s32)(out + 5), n + 4);
    CPSiFree(out);
    CPSiFree(buf);
    CPSiFree(pm);
}

s32 mustget_change_cipher_spec_and_finished(s32 p0) {
    s32 t0 = ((s32 (*)())parse_record)();
    if (t0 != 7) {
        return 1;
    }
    s32 t1 = ((s32 (*)())parse_record)(p0);
    if (t1 != 6) {
        return 1;
    }
    return 0;
}

s32 ssl_connect_try(CPSSoc *c) {
    CPSSslConnection *s = c->ssl;
    s32 r;
    send_client_hello(c);
    for (;;) {
        r = parse_record(c);
        if (r == 9)
            return 1;
        if (r == 4 || s->isResumed != 0)
            break;
    }
    if (s->isResumed != 0) {
        create_key_block((UnkSsl_020bd7e4 *)s);
        if (mustget_change_cipher_spec_and_finished((s32)c) != 0)
            return 1;
        send_change_cipher_spec_and_finished(c);
    } else {
        send_client_key_exchange(c);
        create_master_secret((u8 *)s);
        if (s->hasSession != 0)
            cache_session((W41DnsQuery *)s, (u32)c->remoteIp, c->remotePort);
        create_key_block((UnkSsl_020bd7e4 *)s);
        send_change_cipher_spec_and_finished(c);
        if (mustget_change_cipher_spec_and_finished((s32)c) != 0)
            return 1;
    }
    ((u8 *)s)[0x455] = 8;
    return 0;
}

s32 CPSi_SslConnect(u8 *p0) {
    s32 t0 = *(u8 *)((u8 *)p0 + 0x8);
    s32 t1 = *(u32 *)((u8 *)p0 + 0xc);
    if (t0 != 4) {
        s32 t2 = ((s32 (*)())CPSi_TcpConnectRaw)(p0, t0);
        if (t2 != 0) {
            return 1;
        }
    }
    *(u8 *)((u8 *)t1 + 0x455) = 0;
    *(u32 *)((u8 *)t1 + 0x1d4) = 0;
    *(u8 *)((u8 *)t1 + 0x454) = 0;
    ((s32 (*)())CPSi_sha1_init)((t1 + 0x2ec), 0x1d4, 0);
    CPSi_md5_init((u8 *)(t1 + 0x3a4));
    s32 t3 = ssl_connect_try((CPSSoc *)p0);
    return t3;
}

u8 *CPSi_SslRead(s32 *outLen, CPSSoc *c) {
    CPSSslConnection *s = c->ssl;
    if (s->record != NULL && s->hasAppData == 0) {
        if (tcp_read_raw_nbytes(s->record + s->recordOffset, s->recordLength - s->recordOffset, c) != 0) {
            CPSiFree(s->record);
            s->record = NULL;
            *outLen = 0;
            return NULL;
        }
        parse_record_in_buf((UnkStruct_020bdf28 *)s, s->record);
        if (s->hasAppData == 0)
            s->record = NULL;
    }
    while (s->record == NULL) {
        if (parse_record(c) == 9) {
            *outLen = 0;
            return NULL;
        }
    }
    *outLen = s->recordLength - s->recordOffset;
    return s->record + s->recordOffset;
}

void CPSi_SslConsume(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0xc);
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x828);
    if ((u32)(s32)p0 >= (u32)(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x828) - *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x82c))) {
        s32 t2 = *(u32 *)((u8 *)t0 + 0x824);
        if (t2 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)&CPSiFree))(t2, *(u32 *)((u8 *)&CPSiFree), 0x828, t1);
        }
        *(u32 *)((u8 *)t0 + 0x824) = 0;
        return;
    }
    *(u32 *)((u8 *)t0 + 0x82c) = (*(u32 *)((u8 *)t0 + 0x82c) + (s32)p0);
}

void try_fill_record(CPSSoc *c) {
    CPSSslConnection *ssl = c->ssl;
    u32 n;
    u8 *p;
    u32 rem;
    BOOL done;
    if (ssl->record == 0) {
        if (c->recvLength < 5) return;
        p = CPSi_TcpReadRaw(&n, c);
        n = (p[3] << 8) + p[4] + 5;
        if (n > 0x4805) {
            ssl->state = 9;
            return;
        }
        ssl->record = CPSiAlloc(n);
        if (ssl->record == 0) {
            ssl->state = 9;
            return;
        }
        ssl->recordLength = n;
        ssl->recordOffset = 0;
        ssl->hasAppData = 0;
    } else if (c->recvLength == 0) {
        return;
    }
    p = CPSi_TcpReadRaw(&n, c);
    rem = ssl->recordLength - ssl->recordOffset;
    if (n >= rem) {
        n = rem;
        done = TRUE;
    } else {
        done = FALSE;
    }
    MI_CpuCopy8(p, ssl->record + ssl->recordOffset, n);
    CPSi_SocConsumeRaw(n, c);
    if (done) {
        parse_record_in_buf((UnkStruct_020bdf28 *)ssl, ssl->record);
        if (ssl->hasAppData == 0) ssl->record = 0;
    } else {
        ssl->recordOffset += n;
    }
}

s32 CPSi_SslGetLength(CPSSoc *c) {
    CPSSslConnection *s = c->ssl;
    if (s->record == NULL || s->hasAppData == 0)
        try_fill_record(c);
    if (s->record != NULL && s->hasAppData != 0)
        return s->recordLength - s->recordOffset;
    if (s->record == NULL) {
        if (c->state != 4 || s->state == 9)
            return -1;
    }
    return 0;
}

s32 CPSi_SslWrite2(const u8 *src1, u32 len1, const u8 *src2, u32 len2, CPSSoc *c) {
    s32 chunk;
    u32 total;
    CPSSslConnection *ssl = c->ssl;
    u32 n2;
    s32 left = len1 + len2;
    u8 *rec;
    s32 sent = 0;
    u32 n1;
    do {
        chunk = left > 0xb4f ? 0xb4f : left;
        rec = (u8 *)CPSiAlloc(chunk + 0x19);
        if (rec == 0) {
            break;
        }
        n1 = chunk;
        if (len1 < chunk) {
            n1 = len1;
        }
        n2 = chunk - n1;
        MI_CpuCopy8(src1, rec + 5, n1);
        src1 += n1;
        len1 -= n1;
        MI_CpuCopy8(src2, rec + 5 + n1, n2);
        src2 += n2;
        rec[0] = 0x17;
        rec[1] = 3;
        rec[2] = 0;
        rec[3] = chunk >> 8;
        rec[4] = chunk;
        total = make_ciphertext((UnkStruct_020bdd04 *)ssl, rec);
        if (CPSi_TcpWrite2Raw(rec, total, 0, 0, c) < total) {
            chunk = 0;
        }
        CPSiFree(rec);
        left -= chunk; sent += chunk;
    } while (left != 0 && chunk != 0);
    return sent;
}

void CPSi_SslShutdown(CPSSoc *c) {
    CPSSslConnection *s = c->ssl;
    u8 buf[0x1c];
    if (s->state == 8) {
        buf[0] = 0x15;
        buf[1] = 3;
        buf[2] = 0;
        buf[3] = 0;
        buf[4] = 2;
        buf[5] = 1;
        buf[6] = 0;
        CPSi_TcpWrite2Raw(buf, make_ciphertext((UnkStruct_020bdd04 *)s, buf), 0, 0, c);
    }
    s->state = 0;
}

void CPSi_SslClose(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    *(u8 *)((u8 *)t0 + 0x455) = 0;
    s32 t1 = *(u32 *)((u8 *)t0 + 0x824);
    if (t1 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)&CPSiFree))(t1, *(u32 *)((u8 *)&CPSiFree));
    }
    *(u32 *)((u8 *)t0 + 0x824) = 0;
}

void CPS_SetSsl(s32 p0) {
    ((s32 (*)())OSi_ReferSymbol)(0x2000c54);
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4) + 0xa4);
    if (t0 != 0) {
        *(u8 *)((u8 *)t0 + 0x9) = p0;
    }
}

void CPSi_SslPeriodical(s32 now) {
    s32 en;
    s32 i;
    UnkNode_020bec14 *n;
    en = OS_DisableInterrupts();
    for (i = 0; i < 4; i++) {
        CPSSslSession *e = &session[i];
        if (e->isValid != 0 && now - (s32)e->time > 0x3bd)
            e->isValid = 0;
    }
    OS_RestoreInterrupts(en);
    for (n = (*(UnkList_020bec14 *)&OSi_ThreadInfo).head; n != NULL; n = n->next) {
        CPSSoc *c = n->conn;
        if (c != NULL && c->owner != NULL && c->isSsl != 0 && c->state == 4 && c->ssl->state < 8 &&
            now - (s32)c->stateTime > 0xef && c->waitReason == 2) {
            c->state = 0;
            c->waitReason = 0;
            OS_WakeupThreadDirect((u8 *)c->owner);
        }
    }
}

void CPSi_SslCleanup(void) {
    MI_CpuFill8(session, 0, 0x170);
}

#pragma thumb reset

