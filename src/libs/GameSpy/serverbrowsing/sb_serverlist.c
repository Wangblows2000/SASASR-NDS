#include <nitro/types.h>
#include "libs/GameSpy/serverbrowsing/sb_serverlist.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/gsAvailable.h"
#include "libs/GameSpy/common/hashtable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/serverbrowsing/sb_crypt.h"
#include "libs/GameSpy/serverbrowsing/sb_server.h"
#include "libs/GameSpy/serverbrowsing/sb_serverbrowsing.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/rand.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/extras/extras.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct Ent_020b3830 Ent_020b3830;
typedef struct Key_020b3830 Key_020b3830;
typedef struct UnkAddr_020b3a00 UnkAddr_020b3a00;
typedef struct UnkCtx_020b33d4 UnkCtx_020b33d4;
typedef struct UnkCtx_020b3420 UnkCtx_020b3420;
typedef struct UnkCtx_020b34d4 UnkCtx_020b34d4;
typedef struct UnkCtx_020b352c UnkCtx_020b352c;
typedef struct UnkEnt_020b4034 UnkEnt_020b4034;
typedef struct UnkEntry_020b37ec UnkEntry_020b37ec;
typedef struct UnkGlobal_020b32c0 UnkGlobal_020b32c0;
typedef struct UnkGlobal_020b33d4 UnkGlobal_020b33d4;
typedef struct UnkGlobal_020b3420 UnkGlobal_020b3420;
typedef struct UnkGlobal_020b34d4 UnkGlobal_020b34d4;
typedef struct UnkGlobal_020b352c UnkGlobal_020b352c;
typedef struct UnkGlobal_020b3a00 UnkGlobal_020b3a00;

struct UnkEnt_020b4034 {
    u32 key;
    s32 type;
};

struct UnkCtx_020b3420 {
    u8 pad[0x498];
    char key[0x208];
    s32 ascending;
};

struct UnkGlobal_020b3420 {
    u32 f0;
    UnkCtx_020b3420 *ctx;
};

struct UnkCtx_020b33d4 {
    u8 pad[0x498];
    char key[0x208];
    s32 ascending;
};

struct UnkGlobal_020b33d4 {
    u32 f0;
    UnkCtx_020b33d4 *ctx;
};

struct UnkGlobal_020b32c0 {
    u32 f0;
    SBServerList *ctx;
};

struct UnkEntry_020b37ec {
    char *s;
    s32 refs;
};

struct Key_020b3830 { u32 v; u32 w; };

struct Ent_020b3830 { u32 a; s32 ref; };

struct UnkAddr_020b3a00 {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
};

struct UnkGlobal_020b3a00 {
    char *host;
};

struct UnkCtx_020b34d4 {
    u8 pad[0x498];
    char key[0x208];
    s32 ascending;
};

struct UnkGlobal_020b34d4 {
    u32 f0;
    UnkCtx_020b34d4 *ctx;
};

struct UnkCtx_020b352c {
    u8 pad[0x498];
    char key[0x208];
    s32 ascending;
};

struct UnkGlobal_020b352c {
    u32 f0;
    UnkCtx_020b352c *ctx;
};

#pragma thumb on

s32 PrevSortKeyCompare(void *a, void *b) {
    SBServerList *ctx;
    s32 d;
    double f;
    char *key;

    ctx = (*(UnkGlobal_020b32c0 *)&SBOverrideMasterServer).ctx;
    key = ctx->prevsortinfo.sortkey;
    switch (ctx->prevsortinfo.comparemode) {
    case 0:
        d = SBServerGetIntValue(a, key, 0) - SBServerGetIntValue(b, key, 0);
        break;
    case 1:
        f = SBServerGetFloatValue(a, key, 0.0) - SBServerGetFloatValue(b, key, 0.0);
        if ((*(UnkGlobal_020b32c0 *)&SBOverrideMasterServer).ctx->sortascending == 0) {
            f = 0.0 - f;
        }
        if ((float)f > 0.0f) {
            return 1;
        }
        return -((float)f < 0.0f);
    case 2:
        d = strcmp(SBServerGetStringValue(a, key, data_021136a4), SBServerGetStringValue(b, key, data_021136a4));
        break;
    case 3:
        d = ((s32 (*)(const char *, const char *))stricmp)(SBServerGetStringValue(a, key, data_021136a4), SBServerGetStringValue(b, key, data_021136a4));
        break;
    default:
        return 0;
    }
    if ((*(UnkGlobal_020b32c0 *)&SBOverrideMasterServer).ctx->sortascending == 0) {
        d = -d;
    }
    return d;
}

s32 IntKeyCompare(void **pa, void **pb) {
    UnkCtx_020b33d4 *ctx;
    void *a;
    void *b;
    s32 va;
    s32 d;
    a = *pa;
    b = *pb;
    ctx = (*(UnkGlobal_020b33d4 *)&SBOverrideMasterServer).ctx;
    va = SBServerGetIntValue(a, ctx->key, 0);
    d = va - SBServerGetIntValue(b, ctx->key, 0);
    if (d == 0) {
        return PrevSortKeyCompare(a, b);
    }
    if ((*(UnkGlobal_020b33d4 *)&SBOverrideMasterServer).ctx->ascending == 0) {
        d = -d;
    }
    return d;
}

s32 FloatKeyCompare(void **pa, void **pb) {
    void *a;
    void *b;
    UnkCtx_020b3420 *ctx;
    double va;
    double d;
    a = *pa;
    b = *pb;
    ctx = (*(UnkGlobal_020b3420 *)&SBOverrideMasterServer).ctx;
    va = SBServerGetFloatValue(a, ctx->key, 0.0);
    d = va - SBServerGetFloatValue(b, ctx->key, 0.0);
    if (!((float)d > 0.0f) && !((float)d < 0.0f)) {
        return PrevSortKeyCompare(a, b);
    }
    if ((*(UnkGlobal_020b3420 *)&SBOverrideMasterServer).ctx->ascending == 0) {
        d = 0.0 - d;
    }
    if ((float)d > 0.0f) {
        return 1;
    }
    return -((float)d < 0.0f);
}

s32 StrCaseKeyCompare(void **pa, void **pb) {
    UnkCtx_020b34d4 *ctx;
    void *a;
    void *b;
    char *sa;
    s32 d;
    a = *pa;
    b = *pb;
    ctx = (*(UnkGlobal_020b34d4 *)&SBOverrideMasterServer).ctx;
    sa = SBServerGetStringValue(a, ctx->key, data_021136a4);
    d = strcmp(sa, SBServerGetStringValue(b, ctx->key, data_021136a4));
    if (d == 0) {
        return PrevSortKeyCompare(a, b);
    }
    if ((*(UnkGlobal_020b34d4 *)&SBOverrideMasterServer).ctx->ascending == 0) {
        d = -d;
    }
    return d;
}

s32 StrNoCaseKeyCompare(void **pa, void **pb) {
    UnkCtx_020b352c *ctx;
    void *a;
    void *b;
    char *sa;
    s32 d;
    a = *pa;
    b = *pb;
    ctx = (*(UnkGlobal_020b352c *)&SBOverrideMasterServer).ctx;
    sa = SBServerGetStringValue(a, ctx->key, data_021136a4);
    d = ((s32 (*)(const char *, const char *))stricmp)(sa, SBServerGetStringValue(b, ctx->key, data_021136a4));
    if (d == 0) {
        return PrevSortKeyCompare(a, b);
    }
    if ((*(UnkGlobal_020b352c *)&SBOverrideMasterServer).ctx->ascending == 0) {
        d = -d;
    }
    return d;
}

void SBServerListSort(SBServerList *c, s32 ascending, SortInfo s) {
    s32 (*cmp)(void **, void **);
    switch (s.comparemode) {
    case 0:
        cmp = IntKeyCompare;
        break;
    case 1:
        cmp = FloatKeyCompare;
        break;
    case 2:
        cmp = StrCaseKeyCompare;
        break;
    case 3:
        cmp = StrNoCaseKeyCompare;
        break;
    default:
        cmp = StrNoCaseKeyCompare;
        break;
    }
    if (strlen(c->prevsortinfo.sortkey) == 0) {
        c->prevsortinfo = s;
    } else if (strcmp(s.sortkey, c->currsortinfo.sortkey) != 0) {
        c->prevsortinfo = c->currsortinfo;
    }
    c->currsortinfo = s;
    c->sortascending = ascending;
    SBOverrideMasterServer.value = (const char *)c;
    ArraySort((u8 *)c->servers, (s32)cmp);
}

void SBServerListAppendServer(SBServerList *c, UnkItem_020b3640 item) {
    ArrayAppend((u8 *)c->servers, (s32)&item);
    c->ListCallback(c, 0, item.p, c->instance);
}

s32 SBServerListFindServer(UnkCtx_020b366c *c, u32 v) {
    s32 n = ArrayLength(c->list);
    s32 i;
    for (i = 0; i < n; i++) {
        if (v == *((u32 * (*)(void *, s32))ArrayNth)(c->list, i)) {
            return i;
        }
    }
    return -1;
}

s32 SBServerListFindServerByIP(SBServerList *c, u32 addr, u16 port) {
    s32 n;
    void *p;
    s32 i;
    n = ArrayLength((u8 *)c->servers);
    for (i = 0; i < n; i++) {
        p = *((void ** (*)(void *, s32))ArrayNth)(c->servers, i);
        if (addr == SBServerGetPublicInetAddress(p) && port == SBServerGetPublicQueryPortNBO(p)) {
            return i;
        }
    }
    return -1;
}

void SBServerListAddToDeadList(UnkCtx_020b36f0 *c, void *p) {
    if (c->head == 0) {
        SBServerSetNext(p, 0);
    } else {
        SBServerSetNext(p, (s32)c->head);
    }
    c->head = p;
}

void SBServerListRemoveAt(u8 *p0, s32 p1) {
    s32 t0 = ((s32 (*)())ArrayNth)(*(u32 *)((u8 *)p0 + 0x4));
    s32 t1 = *(u32 *)t0;
    ((s32 (*)())*(u32 *)((u8 *)p0 + 0x488))(p0, 2, *(u32 *)t0, *(u32 *)((u8 *)p0 + 0x494));
    ArrayDeleteAt(*(u32 *)((u8 *)p0 + 0x4), p1);
    SBServerListAddToDeadList((UnkCtx_020b36f0 *)p0, (void *)t1);
}

void SBServerListCount(u8 *p0) {
    ArrayLength((u8 *)*(u32 *)((u8 *)p0 + 0x4));
}

s32 SBServerListNth(u8 *p0) {
    s32 t0 = ((s32 (*)())ArrayNth)(*(u32 *)((u8 *)p0 + 0x4));
    return *(u32 *)t0;
}

void SBFreeDeadList(UnkCtx_020b3760 *c) {
    void *cur;
    void *next;
    if (c->head == 0) {
        return;
    }
    cur = c->head;
    while (cur != 0) {
        next = (void *)SBServerGetNext(cur);
        SBServerFree((u8 *)&cur);
        cur = next;
    }
    c->head = 0;
}

void SBServerListClear(SBServerList *c) {
    s32 n = ArrayLength((u8 *)c->servers);
    s32 i;
    for (i = 0; i < n; i++) {
        SBServerListAddToDeadList((UnkCtx_020b36f0 *)c, *((void ** (*)(void *, s32))ArrayNth)(c->servers, i));
    }
    ArrayClear(c->servers);
    SBFreeDeadList((UnkCtx_020b3760 *)c);
}

void SBAllocateServerList(u8 *p0) {
    s32 t0 = (s32)ArrayNew(4, 0x64, 0);
    *(u32 *)((u8 *)p0 + 0x4) = t0;
    *(u32 *)((u8 *)p0 + 0x7d8) = 0;
}

char *SBRefStr(void *a, char *s) {
    UnkEntry_020b37ec k;
    UnkEntry_020b37ec *e;
    k.s = s;
    e = (UnkEntry_020b37ec *)TableLookup(((void * (*)(void *))SBRefStrHash)(a), (s32)&k);
    if (e != 0) {
        e->refs++;
        return e->s;
    }
    k.s = (char *)goastrdup((s32)s);
    k.refs = 1;
    TableEnter(((void * (*)(void *))SBRefStrHash)(a), &k);
    return k.s;
}

void SBReleaseStr(void *p, u32 key) {
    Key_020b3830 k;
    Ent_020b3830 *e;
    k.v = key;
    e = (Ent_020b3830 *)TableLookup(((void * (*)(void *))SBRefStrHash)(p), (s32)&k);
    if (e != 0) {
        if (--e->ref == 0) {
            ((void (*)(void *, Key_020b3830 *))TableRemove)(((void * (*)(void *))SBRefStrHash)(p), &k);
        }
    }
}

s32 NTSLengthSB(const s8 *s, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (s[i] == 0) {
            return i + 1;
        }
    }
    return -1;
}

void SBServerListInit(UnkStruct_020b387c *c, const char *s1, const char *s2, const char *s3, s32 a4, BOOL force, s32 a6, s32 a7) {
    if (!force && __GSIACResult != 1) {
        return;
    }
    c->f0 = 1;
    SBAllocateServerList((u8 *)c);
    ((void (*)(UnkStruct_020b387c *))SBRefStrHash)(c);
    strcpy(c->fc, s1);
    strcpy(c->f30, s2);
    strcpy(c->f54, s3);
    c->f488 = a6;
    c->f48c = 0;
    c->f494 = a7;
    c->f6a4 = 0;
    c->f6b4 = -1;
    c->f80 = 0;
    c->f7c = 0;
    c->f8 = 0;
    c->f484 = -1;
    c->f480 = 0;
    c->f6a8 = 0;
    c->f6bc = a4;
    c->f498[0] = data_021136a4[0];
    c->f59c[0] = *(volatile u8 *)data_021136a4; /* the ROM loads it twice */
    SBSetLastListErrorPtr((s32)c, (s32)data_021136a4);
    c->f7d4 = 0;
    c->f7d0 = 0x80;
    srand(current_time());
    SocketStartUp();
}

void ErrorDisconnect(SBServerList *o) {
    s32 len = o->inbufferlen;
    if (len > 0) {
        const char *s = sQueryErrorPrefix_sb_serverlist;
        if (len > strlen(s)) {
            const char *s2 = sQueryErrorPrefix_sb_serverlist;
            char *buf = o->inbuffer;
            if (strncmp(buf, s2, strlen(s2)) == 0) {
                SBSetLastListErrorPtr((s32)o, (s32)(buf + strlen(s)));
                o->ListCallback(o, 5, (SBServer)SBNullServer, o->instance);
            }
        }
    }
    o->ListCallback(o, 4, (SBServer)SBNullServer, o->instance);
    SBServerListDisconnect((u8 *)o);
}

u32 StringHash_sb_serverlist(const char *s, u32 n) {
    u32 h = 0;
    int c;
    while ((c = *s) != 0) {
        if (c >= 0 && c < 0x80) {
            c = __lower_mapC[c];
        }
        h *= 0x9ccf9319; h += c;
        s++;
    }
    return h % n;
}

s32 ServerListConnect(UnkStruct_020b3a00 *c) {
    char host[0x80];
    UnkAddr_020b3a00 sa;
    s32 n;
    HOSTENT *he;

    n = StringHash_sb_serverlist(c->fc, 0x14);
    if ((*(UnkGlobal_020b3a00 *)&SBOverrideMasterServer).host != NULL) {
        strcpy(host, (*(UnkGlobal_020b3a00 *)&SBOverrideMasterServer).host);
    } else {
        OS_SPrintf(host, data_021136a8, c->fc, n);
    }
    sa.family = 2;
    sa.port = 0xee70;
    sa.addr = inet_addr(host);
    if (sa.addr == -1) {
        he = SOC_GetHostByName(host);
        if (he == NULL) {
            return 2;
        }
        {
            u8 *d = (u8 *)&sa.addr;
            u8 *src = (u8 *)he->addrList[0];
            d[0] = src[0];
            d[1] = src[1];
            d[2] = src[2];
            d[3] = src[3];
        }
    }
    if (c->f6b4 == -1) {
        c->f6b4 = ((s32 (*)(s32, s32, s32))socket)(2, 1, 0);
        if (c->f6b4 == -1) {
            return 1;
        }
    }
    if (connect(c->f6b4, (const W33SockAddr *)&sa, 8) != 0) {
        ((void (*)(s32))closesocket)(c->f6b4);
        c->f6b4 = -1;
        return 3;
    }
    return 0;
}

void BufferAddNTS(char **dst, const char *s, u32 *cnt) {
    u32 n;
    if (s == 0) {
        s = data_021136a4;
    }
    n = strlen(s) + 1;
    memcpy(*dst, s, n);
    *cnt += n;
    *dst += n;
}

void BufferAddByte(u8 *p0, s32 p1, u8 *p2) {
    *(u8 *)*(u32 *)p0 = p1;
    *(u32 *)p2 = (*(u32 *)p2 + 0x1);
    *(u32 *)p0 = (*(u32 *)p0 + 0x1);
}

void BufferAddInt(u8 **dst, Bytes_020b3b0c v, u32 *cnt) {
    u8 *d = *dst; const u8 *s = (const u8 *)&v; d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
    *cnt += 4;
    *dst += 4;
}

void BufferAddIntLE(u8 **dst, u32 v, u32 *cnt) {
    u32 x = (u8)(v >> 24) | ((v >> 8) & 0x0000ff00) | ((v << 8) & 0x00ff0000) | ((v << 24) & 0xff000000);
    u32 y = 0;
    y |= x << 24;
    y |= (x & 0x0000ff00) << 8;
    y |= (x & 0x00ff0000) >> 8;
    y |= (x & 0xff000000) >> 24;
    ((void (*)(u8 **, u32, u32 *))BufferAddInt)(dst, y, cnt);
}

void BufferAddData(u8 *p0, s32 p1, s32 p2, u8 *p3) {
    ((s32 (*)())memcpy)(*(u32 *)p0);
    *(u32 *)p3 = (*(u32 *)p3 + (s32)p2);
    *(u32 *)p0 = (*(u32 *)p0 + (s32)p2);
}

void SetupListChallenge(UnkStruct_020b3ba0 *o) {
    int i;
    int x;
    o->buf[0] = rand() % 93 + 33;
    x = 0;
    for (i = 1; i < 8; i++) {
        int lt = (o->buf[i - 1] < o->buf[0]) ? 1 : 0;
        int lo = (o->buf[0] < 0x4f) ? 1 : 0;
        int odd = o->buf[0] & 1;
        int par = (i ^ o->buf[i - 1]) & 1;
        x = x ^ par ^ odd ^ lo;
        x ^= lt;
        o->buf[i] = rand() % 93 + 33;
        if ((x != 0 && !(o->buf[i] & 1)) || (x == 0 && (o->buf[i] & 1) == 1)) {
            o->buf[i]++;
        }
    }
}

int SendWithRetry(SBServerList *o, void *a, int b) {
    int res;
    int r;
    int tries = 1;
    do {
        tries--;
        r = ((int (*)(void *, void *, int, int))send)((void *)o->slsocket, a, b, 0);
        if (r > 0 || tries < 0 || o->inbufferlen > 0) {
            break;
        }
        SBServerListDisconnect((u8 *)o);
        res = SBServerListConnectAndQuery((UnkStruct_020b3cac *)o, 0, 0, 2, 0);
        if (res != 0) {
            ErrorDisconnect(o);
            return res;
        }
    } while (tries >= 0);
    if (r <= 0) {
        return 3;
    }
    return 0;
}

#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

s32 SBServerListConnectAndQuery(UnkStruct_020b3cac *c, const char *a, const char *b, u32 flags, u32 extra) {
    u8 buf[0x300];
    u32 cnt;
    u8 *ptr;
    u16 len;
    s32 ret;

    if (a == NULL) {
        a = data_021136a4;
    }
    if (b == NULL) {
        b = data_021136a4;
    }
    if (strlen(a) > 0x100) {
        return 6;
    }
    if (strlen(b) > 0x100) {
        return 6;
    }
    ret = ServerListConnect((UnkStruct_020b3a00 *)c);
    if (ret != 0) {
        return ret;
    }
    c->flags = flags;
    SetupListChallenge((UnkStruct_020b3ba0 *)c);
    cnt = 2;
    ptr = buf + 2;
    BufferAddByte((u8 *)&ptr, 0, (u8 *)&cnt);
    BufferAddByte((u8 *)&ptr, 1, (u8 *)&cnt);
    BufferAddByte((u8 *)&ptr, 3, (u8 *)&cnt);
    BufferAddIntLE(&ptr, c->f6bc, &cnt);
    BufferAddNTS((char **)&ptr, c->fc, &cnt);
    BufferAddNTS((char **)&ptr, c->f30, &cnt);
    BufferAddData((u8 *)&ptr, (s32)c->f74, 8, (u8 *)&cnt);
    BufferAddNTS((char **)&ptr, b, &cnt);
    BufferAddNTS((char **)&ptr, a, &cnt);
    ((void (*)(u8 **, u32, u32 *))BufferAddInt)(&ptr, HTONL(flags), &cnt);
    if (c->flags & 8) {
        ((void (*)(u8 **, u32, u32 *))BufferAddInt)(&ptr, c->f6a8, &cnt);
    }
    if (c->flags & 0x80) {
        BufferAddIntLE(&ptr, extra, &cnt);
    }
    len = (u8)((u16)cnt >> 8) | (((u16)cnt << 8) & 0xff00);
    __memcpy(buf, &len, 2);
    if (((s32 (*)(s32, const void *, s32, s32))send)(c->sock, buf, cnt, 0) <= 0) {
        SBServerListDisconnect((u8 *)c);
        return 3;
    }
    c->state = 3;
    c->f7cc = 0;
    if (c->buf == NULL) {
        c->buf = ((void * (*)(u32))gsimalloc)(0x1000);
        if (c->buf == NULL) {
            return 5;
        }
        c->buflen = 0;
    }
    return 0;
}

void FreePopularValues(SBServerList *o) {
    int i;
    for (i = 0; i < o->numpopularvalues; i++) {
        SBReleaseStr(o, ((u32 *)&o->popularvalues)[i]);
    }
    o->numpopularvalues = 0;
}

void FreeKeyList(SBServerList *o) {
    if (o->keylist != 0) {
        int i;
        for (i = 0; i < ArrayLength((u8 *)o->keylist); i++) {
            SBReleaseStr(o, *((u32 * (*)(void *, int))ArrayNth)(o->keylist, i));
        }
        ArrayFree(o->keylist);
        o->keylist = 0;
    }
}

void SBServerListDisconnect(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x7c);
    if (t0 != 0) {
        gsifree(t0);
    }
    *(u32 *)((u8 *)p0 + 0x80) = 0;
    *(u32 *)((u8 *)p0 + 0x7c) = 0;
    s32 t1 = *(u32 *)((u8 *)p0 + 0x6b4);
    if (t1 != -1) {
        ((s32 (*)())closesocket)(t1);
    }
    *(u32 *)((u8 *)p0 + 0x6b4) = -1;
    *(u32 *)p0 = 1;
    FreeKeyList((SBServerList *)p0);
    *(u32 *)((u8 *)p0 + 0x484) = -1;
    FreePopularValues((SBServerList *)p0);
}

void SBServerListCleanup(u8 *p0) {
    ((s32 (*)())SBServerListDisconnect)();
    SBServerListClear((SBServerList *)p0);
    ((s32 (*)())SBRefStrHashCleanup)(p0);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        ArrayFree((DArrayImplementation *)t0);
    }
    *(u32 *)((u8 *)p0 + 0x4) = 0;
}

void InitCryptKey(SBServerList *o, const s8 *key, int n) {
    int len = strlen(o->queryfromkey);
    s8 *s = o->queryfromkey;
    int i;
    for (i = 0; i < n; i++) {
        o->mychallenge[(s[i % len] * i) % 8] ^= (s8)(o->mychallenge[i % 8] ^ key[i]);
    }
    ((void (*)(void *, s8 *, int))GOACryptInit)((u8 *)o + 0x6c0, o->mychallenge, 8);
}

int ServerSizeForFlags(u32 flags) {
    int n = 5;
    if (flags & 2) {
        n += 4;
    }
    if (flags & 8) {
        n += 4;
    }
    if (flags & 0x10) {
        n += 2;
    }
    if (flags & 0x20) {
        n += 2;
    }
    return n;
}

BOOL FullRulesPresent(s8 *s, int n) {
    int r;
    while (n > 0 && s[0] != 0) {
        r = NTSLengthSB(s, n);
        if (r < 0) {
            return FALSE;
        }
        n -= r;
        s += r;
        r = NTSLengthSB(s, n);
        if (r < 0) {
            return FALSE;
        }
        s += r;
        n -= r;
    }
    if (n == 0) {
        return FALSE;
    }
    return s[0] == 0;
}

BOOL AllKeysPresent(UnkStruct_020b4034 *o, u8 *p, int n) {
    int cnt = ArrayLength(o->list);
    int i;
    for (i = 0; i < cnt; i++) {
        switch (((UnkEnt_020b4034 * (*)(void *, int))ArrayNth)(o->list, i)->type) {
        case 1:
            p += 1;
            n -= 1;
            break;
        case 2:
            p += 2;
            n -= 2;
            break;
        case 0: {
            u8 c;
            int r;
            if (n < 1) {
                return FALSE;
            }
            c = *p;
            p++;
            n--;
            if (c == 0xff) {
                r = NTSLengthSB(p, n);
                if (r == -1) {
                    return FALSE;
                }
                p += r;
                n -= r;
            }
            break;
        }
        default:
            return FALSE;
        }
        if (n < 0) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset

