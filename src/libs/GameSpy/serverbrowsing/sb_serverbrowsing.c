#include <nitro/types.h>
#include "libs/GameSpy/serverbrowsing/sb_serverbrowsing.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/gsAvailable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/qr2/qr2regkeys.h"
#include "libs/GameSpy/serverbrowsing/sb_queryengine.h"
#include "libs/GameSpy/serverbrowsing/sb_serverlist.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"

#pragma thumb on

void ListCallback(SBServerList *c, s32 ev, _SBServer *req, _ServerBrowser *ctx) {
    s32 mode;

    switch (ev) {
    case 0:
        ctx->BrowserCallback(ctx, 0, req, ctx->instance);
        if ((req->state & 3) && (req->state & 0x40)) {
            break;
        }
        if (req->state & 0x2c) {
            break;
        }
        if (ctx->dontUpdate != 0) {
            break;
        }
        if (req->flags & 1) {
            if (ctx->list.state == 0 || ctx->engine.numserverkeys == 0) {
                mode = 1;
            } else {
                mode = 0;
            }
        } else {
            mode = 2;
        }
        if (c->backendgameflags & 0x80) {
            SBQueryEngineUpdateServer((SBQueryEngine *)ctx, req, 0, mode, 1);
        } else {
            SBQueryEngineUpdateServer((SBQueryEngine *)ctx, req, 0, mode, 0);
        }
        break;
    case 1:
        if (!(req->state & 0x43)) {
            ctx->BrowserCallback(ctx, 2, req, ctx->instance);
        } else {
            ctx->BrowserCallback(ctx, 1, req, ctx->instance);
        }
        break;
    case 2:
        if (req->state & 0x2c) {
            SBQueryEngineRemoveServerFromFIFOs((s32)ctx, (s32)req);
        }
        ctx->BrowserCallback(ctx, 3, req, ctx->instance);
        break;
    case 3:
        if (ctx->disconnectFlag != 0) {
            ((void (*)(SBServerList *, s32))SBServerListDisconnect)(c, ctx->disconnectFlag);
        }
        if (ArrayLength((u8 *)c->servers) == 0 || ctx->engine.querylist.count == 0) {
            ctx->BrowserCallback(ctx, 4, NULL, ctx->instance);
        }
        break;
    case 4:
        break;
    case 5:
        ctx->BrowserCallback(ctx, 5, NULL, ctx->instance);
        break;
    case 6:
        SBQueryEngineSetPublicIP((u8 *)ctx, ctx->list.mypublicip);
        break;
    case 7:
        break;
    }
    if (req != NULL && req->publicip == ctx->triggerIP && req->publicport == ctx->triggerPort) {
        ctx->triggerIP = 0;
    }
}

void EngineCallback(void *unused, u32 ev, UnkAddr_020b2f9c *a, _ServerBrowser *c) {
    switch (ev) {
    case 1:
        c->BrowserCallback(c, 2, (SBServer)a, c->instance);
        break;
    case 0:
        c->BrowserCallback(c, 1, (SBServer)a, c->instance);
        break;
    case 2:
        c->BrowserCallback(c, 4, (SBServer)a, c->instance);
        break;
    case 3:
        c->BrowserCallback(c, 6, (SBServer)a, c->instance);
        return;
    }
    if (a != 0 && a->addr == c->triggerIP && a->port == c->triggerPort) {
        c->triggerIP = 0;
    }
}

UnkStruct_020b300c *ServerBrowserNew(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 flag, u32 g, u32 h) {
    UnkStruct_020b300c *p;
    if (flag == 0 && __GSIACResult != 1) {
        return 0;
    }
    p = ((void * (*)(u32))gsimalloc)(sizeof(UnkStruct_020b300c));
    if (p == 0) {
        return 0;
    }
    p->f838 = g;
    p->f83c = h;
    p->f82c = 0;
    SBServerListInit((UnkStruct_020b387c *)p->f4c, (const char *)a, (const char *)b, (const char *)c, d, flag, (s32)ListCallback, (s32)p);
    SBQueryEngineInit((SBQueryEngine *)p, e, f, flag, (u32)EngineCallback, (u32)p);
    return p;
}

void ServerBrowserFree(s32 p0) {
    SBServerListCleanup(((u8 *)p0 + 0x4c));
    SBEngineCleanup((u8 *)p0);
    gsifree(p0);
}

s32 ServerBrowserBeginUpdate2(UnkStruct_020b30ac *m, BOOL async, u32 b, const u8 *keys, s32 nkeys, u32 x, u32 y, u32 z) {
    char buf[0x100] = {0};
    s32 i;
    s32 len;
    s32 r;
    char *s;
    m->f828 = b;
    len = 0;
    m->f40 = 0;
    for (i = 0; i < nkeys; i++) {
        s = qr2_registered_key_list[keys[i]];
        if (len + ((s32 (*)(const char *))strlen)(s) + 1 >= 0x100) {
            break;
        }
        len += OS_SPrintf(buf + len, data_0211368c, s);
        SBQueryEngineAddQueryKey((u8 *)m, keys[i]);
    }
    r = SBServerListConnectAndQuery((UnkStruct_020b3cac *)&m->f4c, buf, (const char *)x, y, z);
    if (r == 0 && !async) {
        while (m->f4c == 3 || (m->f10 > 0 && r == 0)) {
            ((void (*)(s32))msleep)(10);
            r = ((s32 (*)(UnkStruct_020b30ac *))ServerBrowserThink)(m);
        }
    }
    return r;
}

s32 ServerBrowserLimitUpdate(void *m, BOOL async, u32 b, const u8 *keys, s32 nkeys, u32 x, u32 z) {
    return ServerBrowserBeginUpdate2(m, async, b, keys, nkeys, x, 0x80, z);
}

s32 ServerBrowserSendMessageToServer(UnkStruct_020b317c *m, const char *host, u16 port, u32 d, u32 e) {
    return ((s32 (*)(void *, u32, u16, u32, u32))SBSendMessageToServer)(m->f4c, inet_addr(host), (u16)(((port >> 8) & 0xff) | ((port << 8) & 0xff00)), d, e);
}

void ServerBrowserSendNatNegotiateCookieToServer(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = inet_addr((const char *)p1);
    SBSendNatNegotiateCookieToServer(((u8 *)p0 + 0x4c), t0, ((u32)((((u32)(((s32)(s32)p2 >> 8) << 0x18) >> 0x18) | (0xff00 & ((s32)p2 << 8))) << 0x10) >> 0x10), p3);
}

void ServerBrowserRemoveServer(s32 p0) {
    s32 t0 = ((s32 (*)())SBServerListFindServer)(((u8 *)p0 + 0x4c));
    if (t0 != -1) {
        SBServerListRemoveAt(((u8 *)p0 + 0x4c), t0);
    }
}

void ServerBrowserThink(s32 p0) {
    ((s32 (*)())SBQueryEngineThink)();
    SBListThink((SBServerList *)((u8 *)p0 + 0x4c));
}

void ServerBrowserHalt(s32 p0) {
    SBServerListDisconnect(((u8 *)p0 + 0x4c));
    SBEngineHaltUpdates(p0);
}

void ServerBrowserClear(s32 p0) {
    ((s32 (*)())ServerBrowserHalt)();
    SBServerListClear((SBServerList *)((u8 *)p0 + 0x4c));
}

s32 ServerBrowserState(UnkStruct_020b3240 *m) {
    s32 s;
    if (m->f10 > 0) {
        return 2;
    }
    s = m->f4c;
    if (s == 3 || s == 0) {
        return 1;
    }
    if (s == 1) {
        return 0;
    }
    return 3;
}

void ServerBrowserGetServer(s32 p0) {
    SBServerListNth(((u8 *)p0 + 0x4c));
}

void ServerBrowserCount(s32 p0) {
    SBServerListCount(((u8 *)p0 + 0x4c));
}

s32 ServerBrowserSort(UnkStruct_020b327c *m, u32 a, const char *s, u32 d) {
    SortInfo arg;
    arg.comparemode = d;
    strcpy(arg.sortkey, s);
    return ((s32 (*)(void *, u32, SortInfo))SBServerListSort)(m->f4c, a, arg);
}

s32 ServerBrowserGetMyPublicIPAddr(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x6f0);
}

#pragma thumb reset

