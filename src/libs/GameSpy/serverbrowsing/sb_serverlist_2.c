#include <nitro/types.h>
#include "libs/GameSpy/serverbrowsing/sb_serverlist.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/serverbrowsing/sb_crypt.h"
#include "libs/GameSpy/serverbrowsing/sb_server.h"
#include "libs/GameSpy/serverbrowsing/sb_serverbrowsing.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"

typedef struct Buf_020b4cdc Buf_020b4cdc;
typedef struct UnkEnt_020b46dc UnkEnt_020b46dc;
typedef struct UnkKey_020b40f8 UnkKey_020b40f8;
typedef struct UnkKey_020b43d4 UnkKey_020b43d4;

struct UnkKey_020b40f8 {
    const char *name;
    s32 type;
};

struct UnkKey_020b43d4 {
    const char *name;
    s32 type;
};

struct UnkEnt_020b46dc {
    u32 key;
    s32 type;
};

struct Buf_020b4cdc {
    u8 magic[6];
    u8 val[4];
};

#pragma thumb on

s32 ParseServer(UnkStruct_020b40f8 *c, void *srv, char *data, s32 len, s32 usestrs) {
    u32 ip;
    u16 sv;
    u16 port;
    s32 i;
    s32 count;
    s32 orig;
    u8 flags;
    UnkKey_020b40f8 *k;
    s32 idx;
    s32 n;
    char *key;

    flags = data[0];
    orig = len;
    SBServerSetFlags(srv, flags);
    data += 5;
    len -= 5;
    if (flags & 0x10) {
        data += 2;
        len -= 2;
    }
    if (flags & 2) {
        __memcpy(&ip, data, 4);
        data += 4;
        len -= 4;
    } else {
        ip = 0;
    }
    if (flags & 0x20) {
        __memcpy(&port, data, 2);
        data += 2;
        len -= 2;
    } else {
        port = c->port;
    }
    SBServerSetPrivateAddr(srv, ip, port);
    if (flags & 8) {
        __memcpy(&ip, data, 4);
        data += 4;
        len -= 4;
        SBServerSetICMPIP(srv, ip);
    }
    if (flags & 0x40) {
        count = ArrayLength(c->keys);
        for (i = 0; i < count; i++) {
            k = (UnkKey_020b40f8 *)ArrayNth(c->keys, i);
            switch (k->type) {
            case 1:
                SBServerAddIntKeyValue(srv, k->name, (u8)*data);
                data++;
                len--;
                break;
            case 2:
                __memcpy(&sv, data, 2);
                SBServerAddIntKeyValue(srv, k->name, (u16)((u8)(sv >> 8) | ((sv << 8) & 0xff00)));
                data += 2;
                len -= 2;
                break;
            case 0:
                if (usestrs) {
                    idx = (u8)*data;
                    data++;
                    len--;
                } else {
                    idx = 0xff;
                }
                if (idx == 0xff) {
                    SBServerAddKeyValue(srv, (u32)k->name, (u32)data);
                    n = strlen(data) + 1;
                    data += n;
                    len -= n;
                } else {
                    SBServerAddKeyValue(srv, (u32)k->name, (u32)c->strs[idx]);
                }
                break;
            }
        }
        ((void (*)(void *, u8))SBServerSetState)(srv, SBServerGetState(srv) | 1);
    }
    if (flags & 0x80) {
        while (*data != 0 && len > 0) {
            key = data;
            n = strlen(data) + 1;
            data += n;
            len -= n;
            SBServerAddKeyValue(srv, (u32)key, (u32)data);
            n = strlen(data) + 1;
            data += n;
            len -= n;
        }
        len--;
        ((void (*)(void *, u8))SBServerSetState)(srv, SBServerGetState(srv) | 2);
    }
    n = SBServerGetState(srv);
    if (!(flags & 0xc0) && ((n & 1) || (n & 2))) {
        ((void (*)(void *, u8))SBServerSetState)(srv, n & 0xfc);
    }
    return orig - len;
}

s32 IncomingServerParse(void *c, u8 *buf, s32 len) {
    s32 x;
    u16 id;
    s32 hlen;
    u8 flags;
    void *r;
    s32 ret;

    if (len < 1) {
        return 0;
    }
    flags = buf[0];
    hlen = ServerSizeForFlags(flags);
    if (len < hlen) {
        return 0;
    }
    if ((flags & 0x40) && !AllKeysPresent(c, buf + hlen, len - hlen)) {
        return 0;
    }
    if ((flags & 0x80) && !FullRulesPresent(buf + hlen, len - hlen)) {
        return 0;
    }
    if (memcmp(buf + 1, data_021136c4, 4) == 0) {
        return -1;
    }
    ParseServerIPPort(c, buf, len, (u8 *)&x, &id);
    r = SBAllocServer(c, x, id);
    if (SBIsNullServer((s32)r)) {
        return -2;
    }
    ret = ParseServer(c, r, buf, len, 1);
    ((void (*)(void *, void *))SBServerListAppendServer)(c, r);
    return ret;
}

void SBSetLastListErrorPtr(s32 p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x6b0) = p1;
}

#pragma opt_common_subs off

s32 ProcessMainListData(SBServerList *c) {
    s32 len;
    u8 *p;
    s32 n;
    s32 m;
    s32 k;
    UnkKey_020b43d4 key;

    len = c->inbufferlen;
    p = c->inbuffer;
    switch (c->pstate) {
    case 0:
        if (len < 1) {
            goto end;
        }
        n = (p[0] ^ 0xec) + 2;
        if (len < n) {
            goto end;
        }
        k = p[(u32)(n - 1)] ^ 0xea;
        m = n + k;
        if (len < m) {
            goto end;
        }
        InitCryptKey(c, p + n, k);
        c->pstate = 1;
        __memcpy(&c->backendgameflags, p + 1, 2);
        len -= m;
        p += m;
        c->backendgameflags = ((c->backendgameflags >> 8) & 0xff) | ((c->backendgameflags << 8) & 0xff00);
        GOADecrypt(c->cryptkey, p, len);
    case 1:
        if (len < 6) {
            goto end;
        }
        __memcpy(&c->mypublicip, p, 4);
        c->ListCallback(c, 6, (SBServer)SBNullServer, c->instance);
        __memcpy(&c->defaultport, p + 4, 2);
        if (c->defaultport == 0xffff) {
            if (NTSLengthSB(p + 6, len - 6) == -1) {
                goto end;
            }
            SBSetLastListErrorPtr((s32)c, (s32)(p + 6));
            c->ListCallback(c, 5, (SBServer)SBNullServer, c->instance);
            if (c->inbuffer == NULL) {
                goto end;
            }
        }
        p += 6;
        len -= 6;
        if ((c->queryoptions & 2) || c->defaultport == 0xffff) {
            c->pstate = 5;
            c->state = 2;
            goto end;
        }
        c->pstate = 2;
        c->expectedelements = -1;
    case 2:
        if (c->expectedelements == -1) {
            if (len < 1) {
                goto end;
            }
            n = p[0];
            c->expectedelements = n;
            c->keylist = ArrayNew(8, n, NULL);
            if (c->keylist == NULL) {
                return 5;
            }
            p++;
            len--;
        }
        if (c->expectedelements > ArrayLength((u8 *)c->keylist)) {
            do {
                if (len < 2) {
                    break;
                }
                n = NTSLengthSB(p + 1, len - 1);
                if (n == -1) {
                    break;
                }
                key.type = p[0];
                key.name = SBRefStr(c, p + 1);
                ArrayAppend((u8 *)c->keylist, (s32)&key);
                p += n + 1;
                len -= n + 1;
            } while (c->expectedelements > ArrayLength((u8 *)c->keylist));
        }
        if (c->expectedelements > ArrayLength((u8 *)c->keylist)) {
            goto end;
        }
        c->pstate = 3;
        c->expectedelements = -1;
    case 3:
        if (c->expectedelements == -1) {
            if (len < 1) {
                goto end;
            }
            c->expectedelements = p[0];
            p++;
            len--;
            c->numpopularvalues = 0;
        }
        if (c->expectedelements > c->numpopularvalues) {
            do {
                n = NTSLengthSB(p, len);
                if (n == -1) {
                    break;
                }
                c->popularvalues[c->numpopularvalues++] = SBRefStr(c, p);
                p += n;
                len -= n;
            } while (c->expectedelements > c->numpopularvalues);
        }
        if (c->expectedelements > c->numpopularvalues) {
            goto end;
        }
        c->pstate = 4;
    case 4:
        if (len < 5) {
            goto end;
        }
        do {
            n = IncomingServerParse(c, p, len);
            if (n == -2) {
                return 5;
            }
            if (n == -1) {
                c->pstate = 5;
                c->state = 2;
                len -= 5;
                p += 5;
                c->ListCallback(c, 3, (SBServer)SBNullServer, c->instance);
                goto end;
            }
            p += n;
            len -= n;
            if (c->inbuffer == NULL) {
                n = 0;
            }
        } while (n != 0);
        break;
    }
end:
    if (c->inbuffer == NULL) {
        return 0;
    }
    if (len != 0) {
        memmove(c->inbuffer, p, len);
    }
    c->inbufferlen = len;
    return 0;
}

#pragma thumb reset
#pragma opt_common_subs reset

#pragma thumb on

int ProcessPushKeyList(SBServerList *o, u8 *p, int n) {
    UnkEnt_020b46dc item;
    int len;
    int cnt;
    int i;
    cnt = *p;
    p++;
    n--;
    if (o->keylist != 0) {
        FreeKeyList(o);
    }
    o->keylist = ArrayNew(8, cnt, 0);
    if (o->keylist == 0) {
        return 5;
    }
    for (i = 0; i < cnt; i++) {
        if (n < 2) {
            return 4;
        }
        len = NTSLengthSB(p + 1, n - 1);
        if (len == -1) {
            return 4;
        }
        item.type = *p;
        item.key = (u32)SBRefStr(o, p + 1);
        ArrayAppend((u8 *)o->keylist, (s32)&item);
        p += len + 1;
        n -= len + 1;
    }
    return 0;
}

#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

s32 ProcessPlayerSearch(SBServerList *c, u8 *buf, s32 len) {
    u32 a;
    u32 v;
    u16 b;
    s32 n2;
    u8 more;
    char *name;
    s32 i;
    s32 count;
    s32 n;
    u8 *d;

    if (len < 2) {
        return 4;
    }
    more = buf[0];
    count = buf[1];
    buf += 2;
    len -= 2;
    for (i = 0; i < count; i++) {
        name = (char *)buf;
        n = NTSLengthSB(buf, len);
        if (n == -1) {
            return 4;
        }
        len -= n;
        buf += n;
        if (len < 11) {
            return 4;
        }
        len -= 10;
        d = (u8 *)&a; d[0] = buf[0]; d[1] = buf[1]; d[2] = buf[2]; d[3] = buf[3];
        d = (u8 *)&b; d[0] = buf[4]; d[1] = buf[5];
        d = (u8 *)&v; d[0] = buf[6]; d[1] = buf[7]; d[2] = buf[8]; d[3] = buf[9];
        buf += 10;
        v = HTONL(v);
        n2 = NTSLengthSB(buf, len);
        if (n2 == -1) {
            return 4;
        }
        c->PlayerSearchCallback(c, name, a, b, v, buf, c->instance);
        buf += n2;
        len -= n2;
    }
    if (more) {
        c->PlayerSearchCallback(c, NULL, 0, 0, 0, NULL, c->instance);
    }
    return 0;
}

s32 ProcessMaploop(UnkStruct_020b489c *c, u8 *buf, s32 len) {
    char *fields[16];
    u32 v;
    u32 a;
    u16 b;
    u32 key;
    void *r;
    s32 nf;
    s32 i;
    s32 n;
    void (*cb)(struct UnkStruct_020b489c *, void *, u32, s32, char **, void *);

    if (len < 11) {
        return 4;
    }
    {
        u8 *d = (u8 *)&a;
        d[0] = buf[0];
        d[1] = buf[1];
        d[2] = buf[2];
        d[3] = buf[3];
    }
    {
        u8 *d = (u8 *)&b;
        d[0] = buf[4];
        d[1] = buf[5];
    }
    n = SBServerListFindServerByIP((SBServerList *)c, a, b);
    if (n == -1) {
        return 0;
    }
    r = ((void * (*)(UnkStruct_020b489c *, s32))SBServerListNth)(c, n);
    {
        u8 *d = (u8 *)&v;
        d[0] = buf[6];
        d[1] = buf[7];
        d[2] = buf[8];
        d[3] = buf[9];
    }
    key = HTONL(v);
    nf = buf[10];
    len -= 11;
    buf += 11;
    for (i = 0; i < nf && i < 16; i++) {
        if (len < 1) {
            break;
        }
        n = NTSLengthSB(buf, len);
        if (n == -1) {
            return 4;
        }
        fields[i] = (char *)buf;
        buf += n;
        len -= n;
    }
    cb = c->cb;
    if (cb == NULL) {
        return 0;
    }
    cb(c, r, key, i, fields, c->cbArg);
    return 0;
}

int ProcessDeleteServer(void *o, u8 *p, int n) {
    u32 a;
    u16 b;
    u8 *d;
    if (n < 6) {
        return 4;
    }
    d = (u8 *)&a;
    d[0] = p[0];
    d[1] = p[1];
    d[2] = p[2];
    d[3] = p[3];
    d = (u8 *)&b;
    d[0] = p[4];
    d[1] = p[5];
    {
        int idx = SBServerListFindServerByIP(o, a, b);
        if (idx == -1) {
            return 0;
        }
        SBServerListRemoveAt(o, idx);
    }
    return 0;
}

int ProcessPushServer(SBServerList *o, u8 *p, int n) {
    u32 a;
    u16 b;
    void *e;
    int idx;
    if (n < 5) {
        return 4;
    }
    ParseServerIPPort((u8 *)o, p, n, (u8 *)&a, &b);
    idx = SBServerListFindServerByIP(o, a, b);
    if (idx == -1) {
        e = SBAllocServer(o, a, b);
        if (SBIsNullServer((s32)e)) {
            return 5;
        }
    } else {
        e = ((void * (*)(SBServerList *, int))SBServerListNth)(o, idx);
    }
    if (ParseServer((UnkStruct_020b40f8 *)o, e, p, n, 0) < 0) {
        return 4;
    }
    if (idx == -1) {
        ((void (*)(SBServerList *, void *))SBServerListAppendServer)(o, e);
    }
    o->ListCallback(o, 1, e, o->instance);
    return 0;
}

s32 ProcessAdHocData(SBServerList *c) {
    u16 len;
    s32 ret = 0;
    u8 *p;

    if (c->inbufferlen < 3) {
        goto done;
    }
    do {
        p = c->inbuffer;
        {
            u8 *d = (u8 *)&len;
            d[0] = p[0];
            d[1] = p[1];
        }
        len = (u16)(((len >> 8) & 0xff) | ((len << 8) & 0xff00));
        if (len > 0x1000) {
            ret = 4;
            goto done;
        }
        if (c->inbufferlen < len) {
            return 0;
        }
        switch ((s8)p[2]) {
        case 0:
            break;
        case 1:
            ret = ProcessPushKeyList(c, p + 3, len - 3);
            break;
        case 2:
            ret = ProcessPushServer(c, p + 3, len - 3);
            break;
        case 3:
            if (((s32 (*)(s32, u8 *, s32, s32))send)(c->slsocket, p, len, 0) <= 0) {
                return 3;
            }
            break;
        case 4:
            ret = ProcessDeleteServer(c, p + 3, len - 3);
            break;
        case 5:
            ret = ProcessMaploop((UnkStruct_020b489c *)c, p + 3, len - 3);
            break;
        case 6:
            ret = ProcessPlayerSearch(c, p + 3, len - 3);
            break;
        }
        if ((c->inbufferlen -= len) != 0 && c->inbuffer != NULL) {
            memmove(c->inbuffer, c->inbuffer + len, c->inbufferlen);
        }
    } while (ret == 0 && c->inbufferlen >= 3);
done:
    if (ret != 0) {
        ErrorDisconnect(c);
    }
    return ret;
}

int ProcessIncomingData(SBServerList *o) {
    int len;
    int n;
    int r;
    if (!CanReceiveOnSocket((s32)o->slsocket)) {
        return 0;
    }
    len = o->inbufferlen;
    n = ((int (*)(void *, u8 *, int, int))recv)((void *)o->slsocket, o->inbuffer + len, 0x1000 - len, 0);
    r = 0;
    if (n == -1 || n == 0) {
        ErrorDisconnect(o);
        return 3;
    }
    o->inbufferlen += n;
    if (o->state == 2 || o->pstate > 0) {
        GOADecrypt((u8 *)o + 0x6c0, o->inbuffer + len, o->inbufferlen - len);
    }
    if (o->state == 3) {
        r = ProcessMainListData(o);
    }
    if (r != 0) {
        return r;
    }
    if (o->state == 2 && o->inbufferlen > 0) {
        return ProcessAdHocData(o);
    }
    return 0;
}

static inline void Cp2(void *d, const void *s) {
    u8 *dd = (u8 *)d;
    const u8 *ss = (const u8 *)s;
    dd[0] = ss[0];
    dd[1] = ss[1];
}

static inline void Cp4(void *d, const void *s) {
    u8 *dd = (u8 *)d;
    const u8 *ss = (const u8 *)s;
    dd[0] = ss[0];
    dd[1] = ss[1];
    dd[2] = ss[2];
    dd[3] = ss[3];
}

static inline u16 Swap16(u16 v) {
    return (u16)(((v >> 8) & 0xff) | ((v << 8) & 0xff00));
}

static inline void Put16(u8 *d, u16 v) {
    Cp2(d, &v);
}

int SBSendMessageToServer(SBServerList *o, UnkStruct_020b4c28_addr addr, UnkStruct_020b4c28_port port, const void *buf, s32 len) {
    u8 pkt[16];
    int r;
    if (o->state == 1) {
        SBServerListConnectAndQuery((UnkStruct_020b3cac *)o, 0, 0, 2, 0);
    }
    if (o->state == 1) {
        return 3;
    }
    Put16(pkt, Swap16(len + 9));
    pkt[2] = 2;
    Cp4(pkt + 3, &addr);
    Cp2(pkt + 7, &port);
    r = SendWithRetry(o, pkt, 9);
    if (r != 0) {
        return r;
    }
    if (((int (*)(void *, const void *, int, int))send)((void *)o->slsocket, buf, len, 0) < 0) {
        return 3;
    }
    return 0;
}

int SBSendNatNegotiateCookieToServer(void *o, u32 ip, u32 port, u32 val) {
    Buf_020b4cdc buf;
    u8 *d;
    u8 *s;
    buf.magic[0] = 0xfd;
    buf.magic[1] = 0xfc;
    buf.magic[2] = 0x1e;
    buf.magic[3] = 0x66;
    buf.magic[4] = 0x6a;
    buf.magic[5] = 0xb2;
    val = (u8)(val >> 24) | ((val >> 8) & 0x0000ff00) | ((val << 8) & 0x00ff0000) | ((val << 24) & 0xff000000);
    d = buf.val;
    s = (u8 *)&val;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    return ((int (*)(void *, u32, u32, void *, int))SBSendMessageToServer)(o, ip, port, &buf, 10);
}

s32 ProcessLanData(SBServerList *c) {
    u8 buf[1500];
    SOCSockAddrIn from;
    s32 fromlen = 8;
    void *r;

    while (CanReceiveOnSocket(c->slsocket)) {
        if (recvfrom(c->slsocket, buf, 1499, 0, &from, &fromlen) == -1) {
            continue;
        }
        if (SBServerListFindServerByIP(c, from.addr, from.port) != -1) {
            continue;
        }
        r = SBAllocServer(c, from.addr, from.port);
        if (SBIsNullServer((s32)r)) {
            return 5;
        }
        SBServerSetFlags(r, 0x11);
        ((void (*)(SBServerList *, void *))SBServerListAppendServer)(c, r);
    }
    if (((u32 (*)(void))current_time)() - c->lanstarttime > 2000) {
        ((void (*)(s32))closesocket)(c->slsocket);
        c->slsocket = -1;
        c->state = 1;
        c->ListCallback(c, 3, (SBServer)SBNullServer, c->instance);
    }
    return 0;
}

int SBListThink(SBServerList *o) {
    SBFreeDeadList((UnkCtx_020b3760 *)o);
    switch (o->state) {
    case 2:
    case 3:
        return ProcessIncomingData(o);
    case 0:
        return ProcessLanData(o);
    case 1:
        break;
    }
    return 0;
}

#pragma thumb reset

