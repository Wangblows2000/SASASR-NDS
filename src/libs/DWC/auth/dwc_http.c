#include <nitro/types.h>
#include "libs/DWC/auth/dwc_http.h"
#include "libs/DWC/base/dwc_base64.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_entropy.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/NitroWiFi/ssl/ssl.h"

typedef void *(*W60Alloc_02072094)(s32 heap, u32 size);

typedef void (*FreeFn)(u32 a, void *p, u32 c);

typedef void *(*W60Alloc_02072a68)(s32 heap, u32 size);

typedef void (*W60Free_02072a68)(s32 heap, void *p, u32 size);

typedef void *(*AllocFn)(u32 a, u32 size);

#pragma thumb on

s32 DWC_Http_Create(W60Obj_02072094 *o, DWCHttpParam *cfg) {
    W60Alloc_02072094 alloc = cfg->alloc;

    MI_CpuFill8(o, 0, sizeof(W60Obj_02072094));
    o->f1a6c = -1;
    o->f1a70 = -1;
    o->cfg = *cfg;
    o->buf1 = alloc(0, 0xb68);
    if (o->buf1 == NULL) {
        o->res = 1;
        return 1;
    }
    o->buf2 = alloc(0, 0x5ea);
    if (o->buf2 == NULL) {
        o->res = 1;
        return 1;
    }
    if (!DWCi_Http_AllocBuffer((s32)o, o->f1a44, o->cfg.bufSize)) {
        o->res = 1;
        return 1;
    }
    if (!DWCi_Http_ParseUrl((W60Http_02072980 *)o, (const char *)(u32)cfg->url)) {
        o->res = 1;
        return 1;
    }
    o->res = DWCi_Http_WriteRequestLine((u8 *)o);
    if (o->res == 0) {
        o->f1000 = 0xff;
    }
    return o->res;
}

BOOL DWC_Http_FinishHeader(u8 *o) {
    char buf[8];
    s32 v;
    if (DWC_Http_Add_HeaderItem(o, data_0210c378, data_0210c384)) {
        return TRUE;
    }
    v = strlen(strstr(*(char **)(o + 0x1a34), data_0210c38c) + 4);
    if (v != 0) {
        OS_SNPrintf(buf, 7, data_0210c394, v);
        if (DWC_Http_Add_HeaderItem(o, data_0210c398, buf)) {
            return TRUE;
        }
    }
    return FALSE;
}

void DWC_Http_StartThread(u8 *o, u32 prio) {
    *(u32 *)(o + 0x1c4c) = 0;
    OS_InitMutex((OSMutex *)(o + 0x1c34));
    OS_InitMutex((OSMutex *)(o + 0x1a54));
    if (*(u32 *)(o + 0x1018) == 1) {
        sIsTestServer_dwc_http = 1;
    } else {
        sIsTestServer_dwc_http = 0;
    }
    if (*(u32 *)(o + 0x1be0) == 0 || OS_IsThreadTerminated(o + 0x1b74)) {
        OS_CreateThread((OSThread *)(o + 0x1b74), ((void (*)(void *))DWCi_Http_Thread), (u32)o, (u32)(o + 0x1000), 0x1000, prio);
        OS_WakeupThreadDirect(o + 0x1b74);
    }
}

void DWC_Http_Abort(u8 *o) {
    if (o[0x1000] == 0xff) {
        OS_LockMutex((OSMutex *)(o + 0x1c34));
        *(u32 *)(o + 0x1c4c) = 1;
        OS_UnlockMutex((s32)(o + 0x1c34));
    }
}

s32 DWCi_Http_CheckAbort(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x1130) == 1) {
        OS_GetLowEntropyData((u32 *)((u8 *)p0 + 0x1a10));
        CPS_SslAddRandomSeed(((u8 *)p0 + 0x1a10), 0x20);
    }
    OS_LockMutex((OSMutex *)((u8 *)p0 + 0x1c34));
    if (*(u32 *)((u8 *)p0 + 0x1c4c) == 1) {
        OS_UnlockMutex((s32)((u8 *)p0 + 0x1c34));
        return 0;
    }
    OS_UnlockMutex((s32)((u8 *)p0 + 0x1c34));
    OS_Sleep(0xa);
    return 1;
}

void DWCi_Http_InitSocket(u8 *o) {
    MI_CpuFill8(o + 0x1138, 0, 0xa0);
    *(u32 *)(o + 0x1180) = 0xb68;
    *(u32 *)(o + 0x1184) = *(u32 *)(o + 0x1a08);
    *(u32 *)(o + 0x118c) = 0x5ea;
    *(u32 *)(o + 0x1190) = *(u32 *)(o + 0x1a0c);
    CPS_SocRegister((s32)(o + 0x1138));
}

void DWCi_Http_ResolveHost(s32 p0) {
    ((s32 (*)())CPS_Resolve)(*(u32 *)((u8 *)p0 + 0x1124), 0x1124);
}

BOOL DWCi_Http_ParseLength(u8 *o) {
    char **buf = (char **)(o + 0x1a44);
    char *s = buf[0];
    char *q;
    s32 len;
    char *p;
    char c;
    if (strstr(s, data_0210c38c) == NULL) {
        return FALSE;
    }
    s = strstr(s, data_0210c38c) + 4;
    OS_LockMutex((OSMutex *)(o + 0x1a54));
    *(s32 *)(o + 0x1a70) = buf[1] - s;
    ((void (*)(void *))OS_UnlockMutex)(o + 0x1a54);
    p = strstr(buf[0], data_0210c3a8);
    if (p == NULL) {
        return TRUE;
    }
    len = strlen(data_0210c3a8);
    q = strstr(p + len, data_0210c3bc);
    c = *q;
    *q = 0;
    OS_LockMutex((OSMutex *)(o + 0x1a54));
    *(s32 *)(o + 0x1a6c) = ((s32 (*)(const char *))atoi)(p + len);
    ((void (*)(void *))OS_UnlockMutex)(o + 0x1a54);
    *q = c;
    return TRUE;
}

void DWCi_Http_Thread(UnkCtx_020723d4 *p) {
    s32 n;
    UnkSub_020723d4 *sub;
    UnkSsl_020723d4 *ssl;
    DWCHttpBuffer *buf;
    s32 sock;
    s32 len;
    s32 max;
    char *cur;
    void *data;
    u64 t0;
    BOOL ready = 0;
    u64 lim;
    s32 timeout;
    char *req;

    sub = &p->sub;
    buf = &p->buf;
    ssl = &p->sub.sslBody;
    timeout = p->timeout;
    if (timeout <= 0) {
        timeout = 60000;
    }
    DWCi_Http_InitSocket((u8 *)p);
    sock = ((s32 (*)(UnkCtx_020723d4 *))DWCi_Http_ResolveHost)(p);
    if (sock == 0) {
        p->state = 2;
        return;
    }
    p->sock = sock;
    CPS_SocUse();
    if (p->useSsl == 1) {
        MI_CpuFill8(ssl, 0, sizeof(UnkSsl_020723d4));
        ssl->cb = DWCi_Http_CertCallback;
        ssl->f800 = p->f1124;
        sub->ssl = ssl;
        CPS_SetRootCa((s32)kRootCaList_dwc_http, 0xc);
        CPS_SetSsl(1);
    }
    CPS_SocBind(0, p->port, sock);
    if (CPS_TcpConnect()) {
        p->state = 3;
        CPS_SocRelease();
        CPS_SocUnRegister();
        return;
    }
    req = p->req;
    n = CPS_SocWrite(req, strlen(req));
    if (n <= 0) {
        p->state = 5;
        goto fail;
    }
    CPS_SocFlush();
    if (!DWCi_Http_CheckAbort((s32)p)) {
        p->state = 7;
        goto fail;
    }
    buf->cur = buf->start;
    buf->end = buf->start + buf->size;
    t0 = OS_GetTick();
    lim = timeout;
    for (;;) {
        if (CPSMyIp == 0) {
            p->state = 5;
            goto fail;
        }
        n = CPS_SocGetLength();
        if (n < 0) {
            break;
        }
        if (n > 0) {
            t0 = OS_GetTick();
            data = (void *)CPS_SocRead((u8 *)&n);
            if (data == 0) {
                break;
            }
            len = n;
            max = buf->end - 1 - buf->cur;
            if (len >= max) {
                len = max;
            }
            MI_CpuCopy8(data, buf->cur, len);
            cur = buf->cur;
            buf->cur = cur + len;
            cur[len] = 0;
            if (ready == 1) {
                OS_LockMutex((OSMutex *)p->mutex);
                p->recvd += len;
                ((void (*)(void *))OS_UnlockMutex)(p->mutex);
            } else {
                ready = DWCi_Http_ParseLength((u8 *)p);
            }
            if ((u32)n > (u32)len) {
                CPS_SocConsume(n);
                break;
            }
            CPS_SocConsume(len);
        }
        if (p->total >= 0 && p->recvd >= p->total) {
            break;
        }
        if (lim < _ll_udiv((OS_GetTick() - t0) << 6, 0x82ea)) {
            p->state = 6;
            goto fail;
        }
        if (!DWCi_Http_CheckAbort((s32)p)) {
            p->state = 7;
            goto fail;
        }
    }
    CPS_TcpShutdown();
    CPS_TcpClose();
    CPS_SocRelease();
    CPS_SocUnRegister();
    p->state = 8;
    return;
fail:
    CPS_TcpShutdown();
    CPS_TcpClose();
    CPS_SocRelease();
    CPS_SocUnRegister();
}

void DWC_Http_Destroy(u8 *o) {
    FreeFn fn = *(FreeFn *)(o + 0x1014);
    if (o == NULL) {
        return;
    }
    DWCi_Http_FreeResultEntries(o, (DWCHttpEntry *)(o + 0x1a74), 0x20);
    DWCi_Http_FreeBuffer((s32)o, o + 0x1a44);
    DWCi_Http_FreeBuffer((s32)o, o + 0x1a34);
    if (*(void **)(o + 0x1a08) != NULL) {
        fn(0, *(void **)(o + 0x1a08), 0);
        *(void **)(o + 0x1a08) = NULL;
    }
    if (*(void **)(o + 0x1a0c) != NULL) {
        fn(0, *(void **)(o + 0x1a0c), 0);
        *(void **)(o + 0x1a0c) = NULL;
    }
    MI_CpuFill8(o, 0, 0x1c50);
}

static inline s32 reserve(u8 *o, DWCHttpBuffer *b, s32 n) {
    return DWCi_Http_AllocBuffer((s32)o, (u8 *)b, n + 0x400);
}

s32 DWCi_Http_WriteRequestLine(u8 *o) {
    DWCHttpBuffer *b = (DWCHttpBuffer *)(o + 0x1a34);
    const char *fmt = data_0210c3c0;
    s32 len;
    if (*(u32 *)(o + 0x1008) != 0) {
        fmt = data_0210c414;
    }
    len = strlen(*(char **)(o + 0x1124));
    len += strlen(fmt) - 4 + strlen(*(char **)(o + 0x1128));
    if (reserve(o, (DWCHttpBuffer *)(o + 0x1a34), len) != 1) {
        return 1;
    }
    b->cur += OS_SNPrintf(b->cur, b->size, fmt, *(char **)(o + 0x1128), *(char **)(o + 0x1124));
    return 0;
}

#pragma thumb reset

/* Growable text buffer embedded at +0x1a34/+0x1a44 of the module context
 * (grown by DWCi_Http_GrowBuffer). */

#pragma thumb on

BOOL DWC_Http_Add_HeaderItem(u8 *o, const char *key, const char *val) {
    s32 n;
    char *p;
    char c;
    DWCHttpBuffer *b = (DWCHttpBuffer *)(o + 0x1a34);
    n = strlen(val) + (strlen(data_0210c434) - 4 + strlen(key));
    if (n + 1 > b->end - b->cur) {
        if (!DWCi_Http_GrowBuffer(o, b, n - (b->end - b->cur) + 1)) {
            return TRUE;
        }
    }
    p = strstr(b->start, data_0210c38c) + 2;
    c = *p;
    memmove(p + n, p, strlen(p) + 1);
    p[OS_SNPrintf(p, n + 1, data_0210c434, key, val)] = c;
    b->cur += n;
    return FALSE;
}

#pragma thumb reset

/* Growable text buffer embedded at +0x1a34/+0x1a44 of the module context
 * (grown by DWCi_Http_GrowBuffer). */

#pragma thumb on

BOOL DWC_Http_Add_PostBase64Item(u8 *o, const char *name, u64 v) {
    s32 vl;
    s32 n;
    s32 avail;
    char *p;
    DWCHttpBuffer *b = (DWCHttpBuffer *)(o + 0x1a34);
    const char *fmt = data_0210c440;
    if (*(u32 *)(o + 0x1a30) != 0) {
        fmt = data_0210c444;
    }
    (*(u32 *)(o + 0x1a30))++;
    vl = ((s32 (*)(u64, char *, s32))DWC_Base64Encode)(v, NULL, 0);
    n = vl + (strlen(fmt) - 2 + strlen(name));
    avail = b->end - b->cur;
    if (n > avail) {
        if (!DWCi_Http_GrowBuffer(o, b, n - avail + 1)) {
            return TRUE;
        }
        avail = b->end - b->cur;
    }
    b->cur += OS_SNPrintf(b->cur, avail, fmt, name);
    if (((s32 (*)(u64, char *, s32))DWC_Base64Encode)(v, b->cur, b->end - b->cur - 1) < 0) {
        return TRUE;
    }
    p = b->cur;
    b->cur = p + vl;
    p[vl] = 0;
    return FALSE;
}

#pragma thumb reset

/* Growable text buffer embedded at +0x1a34/+0x1a44 of the module context
 * (grown by DWCi_Http_GrowBuffer). */

#pragma thumb on

BOOL DWC_Http_Add_PostText(u8 *o, const char *s) {
    s32 n;
    s32 avail;
    s32 r;
    DWCHttpBuffer *b = (DWCHttpBuffer *)(o + 0x1a34);
    n = strlen(s);
    avail = b->end - b->cur;
    if (n > avail) {
        if (!DWCi_Http_GrowBuffer(o, b, n - avail + 1)) {
            return TRUE;
        }
        avail = b->end - b->cur;
    }
    r = OS_SNPrintf(b->cur, avail, data_0210c44c, s);
    if (r != n) {
        return TRUE;
    }
    b->cur += r;
    return FALSE;
}

s32 DWCi_Http_CertCallback(s32 p0) {
    s32 v0 = (s32)p0;
    if ((0x8000 & (s32)p0) != 0) {
        v0 = (v0 & -32769);
    }
    return v0;
}

s32 DWCi_Http_AllocBuffer(s32 p0, u8 *p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1010);
    if ((s32)p2 == 0) {
        return 0;
    }
    s32 t1 = ((s32 (*)())t0)(0, p2, t0);
    *(u32 *)p1 = t1;
    if (t1 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)p1 + 0x4) = t1;
    *(u32 *)((u8 *)p1 + 0x8) = (t1 + (s32)p2);
    *(u32 *)((u8 *)p1 + 0xc) = p2;
    return 1;
}

void DWCi_Http_FreeBuffer(s32 p0, u8 *p1) {
    u32 t0 = *(u32 *)((u8 *)p0 + 0x1014);
    u32 t1 = *(u32 *)p1;
    if (t1 != 0) {
        ((s32 (*)())t0)(0, t1, 0, t0);
    }
    MI_CpuFill8(p1, 0, 0x10);
}

#pragma thumb reset

/* Growable text buffer embedded at +0x1a34/+0x1a44 of the module context
 * (grown by DWCi_Http_GrowBuffer). */

#pragma thumb on

BOOL DWCi_Http_GrowBuffer(u8 *o, DWCHttpBuffer *b, s32 n) {
    AllocFn alloc = *(AllocFn *)(o + 0x1010);
    FreeFn fr = *(FreeFn *)(o + 0x1014);
    char *nb;
    if (n <= 0) {
        return FALSE;
    }
    nb = alloc(0, b->size + n);
    if (nb == NULL) {
        return FALSE;
    }
    MI_CpuCopy8(b->start, nb, b->size);
    fr(0, b->start, 0);
    if (nb == NULL) {
        return FALSE;
    }
    b->cur += nb - b->start;
    b->start = nb;
    b->size += n;
    b->end = nb + b->size;
    return TRUE;
}

BOOL DWCi_Http_ParseUrl(W60Http_02072980 *o, const char *url) {
    char *port = NULL;
    char *p;

    if (strlen(url) >= 0x100) {
        return (BOOL)port;
    }
    strncpy(o->url, url, 0x100);
    if (strlen(url) != strlen(o->url)) {
        return (BOOL)port;
    }
    if (strstr(o->url, data_0210c450)) {
        o->host = o->url + 7;
        o->ssl = (s32)port;
        o->port = 80;
    } else {
        p = strstr(o->url, data_0210c458);
        if (p == NULL) {
            return (BOOL)port;
        }
        o->host = p + 8;
        o->ssl = 1;
        o->port = 443;
    }
    p = strstr(o->host, data_0210c464);
    if (p != NULL) {
        port = p + 1;
        *p = 0;
    }
    p = strstr(o->host, data_0210c468);
    if (p == NULL) {
        o->path = NULL;
    } else {
        *p = 0;
        o->path = p + 1;
    }
    if (port != NULL) {
        o->port = ((s32 (*)(const char *))atoi)(port);
    }
    return TRUE;
}

BOOL DWCi_Http_AddResultEntry(u8 *o, DWCHttpEntryList *l, const char *key, const char *val) {
    W60Alloc_02072a68 alloc = *(W60Alloc_02072a68 *)(o + 0x1010);
    W60Free_02072a68 free = *(W60Free_02072a68 *)(o + 0x1014);

    if (l->count > l->max) {
        return FALSE;
    }
    l->entries[l->count].key = alloc(0, strlen(key) + 1);
    if (l->entries[l->count].key != NULL) {
        l->entries[l->count].value = alloc(0, strlen(val) + 1);
        if (l->entries[l->count].value != NULL) {
            strcpy(l->entries[l->count].key, key);
            strcpy(l->entries[l->count].value, val);
            l->count++;
            return TRUE;
        }
    }
    if (l->entries[l->count].key != NULL) {
        free(0, l->entries[l->count].key, 0);
        l->entries[l->count].key = NULL;
    }
    if (l->entries[l->count].value != NULL) {
        free(0, l->entries[l->count].value, 0);
        l->entries[l->count].value = NULL;
    }
    return FALSE;
}

BOOL DWC_Http_ParseResult(UnkCtx_02072b2c *ctx, s32 mode) {
    DWCHttpEntryList tbl;
    char c1;
    char c2;
    char *hdrEnd;
    char *bodyEnd;
    char c3;
    char *code;
    char cs;
    char *sp;
    char *start;
    char *line;
    char *sep;
    char *val;
    char *eol;

    tbl.entries = (DWCHttpEntry *)ctx->entries;
    tbl.max = 0x20;
    tbl.count = 0;
    MI_CpuFill8(ctx->entries, 0, 0x100);
    start = ctx->buf;
    hdrEnd = strstr(start, data_0210c38c);
    if (hdrEnd == 0) {
        return FALSE;
    }
    bodyEnd = hdrEnd + 4 + strlen(hdrEnd + 4);
    sp = strstr(start, data_0210c46c);
    if (sp == 0) {
        return FALSE;
    }
    code = sp + 1;
    cs = code[3];
    code[3] = 0;
    if (DWCi_Http_AddResultEntry((u8 *)ctx, &tbl, data_0210c470, code) != 1) {
        code[3] = cs;
        return FALSE;
    }
    code[3] = cs;
    if (mode == 1 || strncmp(code, data_0210c47c, 3) != 0) {
        return TRUE;
    }
    line = strstr(code + 4, data_0210c3bc);
    if (line == 0) {
        return FALSE;
    }
    line += 2;
    while (line[0] != '\r' && line[1] != '\n') {
        sep = strstr(line, data_0210c480);
        if (sep == 0) {
            break;
        }
        c1 = *sep;
        *sep = 0;
        val = sep + 2;
        eol = strstr(val, data_0210c3bc);
        if (eol == 0) {
            *sep = c1;
            break;
        }
        c2 = *eol;
        *eol = 0;
        if (DWCi_Http_AddResultEntry((u8 *)ctx, &tbl, line, val) != 1) {
            *sep = c1;
            *eol = c2;
            return FALSE;
        }
        line = val + strlen(val) + 2;
        *sep = c1;
        *eol = c2;
    }
    line = hdrEnd + 4;
    while (line < bodyEnd) {
        sep = strstr(line, data_0210c484);
        if (sep == 0) {
            break;
        }
        c3 = *sep;
        *sep = 0;
        val = sep + 1;
        eol = strstr(val, data_0210c488);
        if (eol == 0) {
            eol = strstr(val, data_0210c3bc);
        }
        if (eol != 0) {
            c2 = *eol;
            *eol = 0;
        }
        if (DWCi_Http_AddResultEntry((u8 *)ctx, &tbl, line, val) != 1) {
            *sep = c3;
            if (eol != 0) {
                *eol = c2;
            }
            return FALSE;
        }
        line = val + strlen(val) + 1;
        *sep = c3;
        if (eol != 0) {
            *eol = c2;
        }
    }
    return TRUE;
}

void *DWC_Http_GetResultItem(UnkStruct_02072cf4 *o, const char *name) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if (o->tab[i].key == NULL) {
            break;
        }
        if (strcmp(name, o->tab[i].key) == 0) {
            return o->tab[i].value;
        }
    }
    return NULL;
}

s32 DWC_Http_GetBase64ResultItem(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = ((s32 (*)())DWC_Http_GetResultItem)();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = strlen((const char *)t0);
    s32 t2 = DWC_Base64Decode((const char *)t0, t1, (u8 *)p2, p3);
    if (t2 != -1) {
        if ((u32)t2 < (u32)(s32)p3) {
            *(u8 *)((u8 *)p2 + t2) = 0;
        }
    }
    return t2;
}

s32 DWC_Http_CopyResultItem(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = ((s32 (*)())DWC_Http_GetResultItem)();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = strlen((const char *)t0);
    if (t1 >= (s32)p3) {
        return 0;
    }
    strcpy((char *)p2, (const char *)t0);
    return 1;
}

void DWCi_Http_FreeResultEntries(u8 *o, DWCHttpEntry *tab, s32 n) {
    FreeFn fr = *(FreeFn *)(o + 0x1014);
    s32 i;
    for (i = 0; i < n; i++) {
        DWCHttpEntry *e = &tab[i];
        if (tab[i].key != NULL) {
            fr(0, tab[i].key, 0);
            e->key = NULL;
        }
        if (e->value != NULL) {
            fr(0, e->value, 0);
            e->value = NULL;
        }
    }
}

#pragma thumb reset

