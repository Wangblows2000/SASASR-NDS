#include <nitro/types.h>
#include "libs/GameSpy/gp/gpi.h"
#include "libs/GameSpy/common/hashtable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gpiBuddy.h"
#include "libs/GameSpy/gp/gpiBuffer.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/gp/gpiConnect.h"
#include "libs/GameSpy/gp/gpiInfo.h"
#include "libs/GameSpy/gp/gpiKeys.h"
#include "libs/GameSpy/gp/gpiOperation.h"
#include "libs/GameSpy/gp/gpiPeer.h"
#include "libs/GameSpy/gp/gpiProfile.h"
#include "libs/GameSpy/gp/gpiSearch.h"
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/rand.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"

typedef struct Pair_020a3920 Pair_020a3920;

struct Pair_020a3920 {
    s32 a;
    s32 b;
};

#pragma thumb on

int gpiInitialize(GPIConnection **out, s32 a1, s32 a2, s32 a3) {
    GPIConnection *o;
    int rc;
    int i;
    *out = 0;
    o = ((void * (*)(u32))gsimalloc)(sizeof(GPIConnection));
    if (o == 0)
        return 1;
    ((void (*)(void *, s32, u32))memset)(o, 0, sizeof(GPIConnection));
    o->errorString[0] = 0;
    o->errorCode = 0;
    o->infoCaching = 1;
    o->infoCachingBuddyOnly = 0;
    o->simulation = 0;
    o->firewall = 0;
    o->productID = a1;
    o->namespaceID = a2;
    o->partnerID = a3;
    if (gpiInitProfiles((u8 *)&o) == 0) {
        gsifree((s32)o);
        return 1;
    }
    o->diskCache = 0;
    for (i = 0; i < 9; i++) {
        ((Pair_020a3920 *)&o->callbacks)[i].a = 0;
        ((Pair_020a3920 *)&o->callbacks)[i].b = 0;
    }
    rc = gpiReset((UnkStruct_020a3a3c **)&o);
    if (rc != 0) {
        gpiDestroy((u8 *)&o);
        return rc;
    }
    SocketStartUp();
    srand(current_time());
    *out = o;
    return 0;
}

void gpiDestroy(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    gpiDisconnect((u8 **)p0, 1);
    gpiStatusInfoKeysDestroy(p0);
    TableFree((HashImplementation *)*(u32 *)((u8 *)t0 + 0x5c8));
    gsifree(t0);
    *(u32 *)p0 = 0;
}

s32 gpiResetProfile(s32 p0, u8 *p1) {
    *(u32 *)((u8 *)p1 + 0x8) = 0;
    *(u32 *)((u8 *)p1 + 0xc) = 0;
    *(u32 *)((u8 *)p1 + 0x14) = 0;
    *(u32 *)((u8 *)p1 + 0x18) = 0;
    *(u32 *)((u8 *)p1 + 0x1c) = 0;
    return 1;
}

#define FREE_NULL(p) do { ((void (*)(void *))gsifree)(p); (p) = NULL; } while (0)

s32 gpiReset(UnkStruct_020a3a3c **conn) {
    UnkStruct_020a3a3c *g;
    s32 r;

    g = *conn;
    g->s110[0] = 0;
    g->s12F[0] = 0;
    g->s144[0] = 0;
    g->unk1F0 = -1;
    g->unk1F4 = 0;
    g->b1F8.len = 0;
    g->b1F8.cap = 0;
    g->b1F8.pos = 0;
    FREE_NULL(g->b1F8.data);
    g->b1F8.data = NULL;
    g->b208.len = 0;
    FREE_NULL(g->b208.data);
    g->b208.data = NULL;
    g->b210.len = 0;
    g->b210.cap = 0;
    g->b210.pos = 0;
    FREE_NULL(g->b210.data);
    g->b210.data = NULL;
    g->b5E0.len = 0;
    g->b5E0.cap = 0;
    g->b5E0.pos = 0;
    FREE_NULL(g->b5E0.data);
    g->b5E0.data = NULL;
    g->b5F0.len = 0;
    g->b5F0.cap = 0;
    g->b5F0.pos = 0;
    FREE_NULL(g->b5F0.data);
    g->b5F0.data = NULL;
    gpiStatusInfoKeysDestroy((u8 *)conn);
    r = gpiStatusInfoKeysInit((u8 *)&g);
    if (r != 0) {
        gpiDestroy((u8 *)&g);
        return r;
    }
    g->unk234 = 2;
    while (g->reqs != NULL) {
        gpiRemoveOperation((u8 **)conn, g->reqs);
    }
    g->reqs = NULL;
    g->unk5D0 = 0;
    gpiProfileMap((W36Obj *)conn, gpiResetProfile, 0);
    g->unk19C = 0;
    g->unk1A0 = 0;
    g->unk198 = 0;
    g->unk238 = 0;
    g->unk5BC = 0;
    g->unk5D4 = 0;
    g->unk23C = -1;
    g->name[0] = 0;
    g->pass[0] = 0;
    g->unk630 = 0;
    return 0;
}

#pragma thumb reset

/* growable text buffer used by the presence connection (0x020a3xxx-0x020a8xxx) */

#pragma thumb on

s32 gpiProcessConnectionManager(W97Conn_gpiProcessConnectionManager **conn) {
    void *op;
    s32 len;
    s32 closed = 0;
    W97Conn_gpiProcessConnectionManager *o = *conn;
    u32 now = current_time();
    char *next;
    char *in;
    char *str;
    s32 id;
    s32 r;
    BOOL loop;

    do {
        gpiAddLocalInfo((u8 **)conn, &o->outBuf);
        if (o->outBuf.len > 0)
            o->kaTime = now;
        r = ((s32 (*)(W97Conn_gpiProcessConnectionManager **, s32, GPIBuffer *, s32 *, s32, const char *))gpiSendFromBuffer)(conn, o->sock, &o->outBuf, &closed, 1, data_02110064);
        if (r != 0)
            return r;
        r = gpiRecvToBuffer((u8 **)conn, o->sock, &o->sockBuf, &len, &closed, data_02110064);
        if (r != 0) {
            if (r == 3) {
                ((void (*)(W97Conn_gpiProcessConnectionManager **, s32, const char *))gpiSetError)(conn, 5, data_02110068);
                gpiCallErrorCallback((u8 **)conn, 3, 1);
                return 3;
            }
            return r;
        }
        while ((next = strstr(o->sockBuf.buffer, data_02110094)) != NULL) {
            o->kaTime = now;
            *next = 0;
            gsDebugFormat(1, 0, 0x20, data_0211009c, o->sockBuf.buffer);
            len = next - o->sockBuf.buffer;
            if (len > o->inputSize) {
                char *tmp;
                o->inputSize += (len < 0x800) ? 0x800 : len;
                tmp = ((void * (*)(void *, u32))gsirealloc)(o->input, o->inputSize + 1);
                if (tmp == NULL) {
                    ((void (*)(W97Conn_gpiProcessConnectionManager **, const char *))gpiSetErrorString)(conn, data_021100a8);
                    return 1;
                }
                o->input = tmp;
            }
            ((void (*)(void *, const void *, u32))memcpy)(o->input, o->sockBuf.buffer, len + 1);
            next += 7;
            o->sockBuf.len -= next - o->sockBuf.buffer;
            ((void (*)(void *, const void *, u32))memmove)(o->sockBuf.buffer, next, o->sockBuf.len + 1);
            in = o->input;
            str = strstr(in, data_021100b8);
            if (str != NULL) {
                id = ((s32 (*)(const char *))atoi)(str + 4);
                if (!gpiFindOperation((u8 **)conn, (GPIOperation **)&op, id)) {
                    gsDebugFormat(1, 0, 1, data_021100c0, id);
                } else {
                    r = gpiProcessOperation(conn, op, (int)o->input);
                    if (r != 0)
                        return r;
                }
            } else {
                if (gpiCheckForError((u8 **)conn, in, 1))
                    return 4;
                in = o->input;
                if (((s32 (*)(const char *, const char *, u32))strncmp)(in, data_021100e8, 4) == 0) {
                    r = gpiProcessRecvBuddyMessage((W97Conn_gpiProcessRecvBuddyMessage **)conn, in);
                    if (r != 0)
                        return r;
                } else if (((s32 (*)(const char *, const char *, u32))strncmp)(in, data_021100f0, 4) == 0) {
                } else if (((s32 (*)(const char *, const char *, u32))strncmp)(in, data_021100f8, 4) == 0) {
                    ((void (*)(char *, const char *, char *, s32))gpiValueForKey)(in, data_021100f8, o->ticket, 0x19);
                } else if (((s32 (*)(const char *, const char *, u32))strncmp)(in, data_02110100, 5) == 0) {
                    r = gpiProcessRecvBuddyStatusInfo((W97Conn_gpiProcessRecvBuddyStatusInfo **)conn, in);
                    if (r != 0)
                        return r;
                } else {
                    gsDebugFormat(1, 0, 1, data_02110108);
                }
            }
        }
        if (closed && o->connectState != 5) {
            ((void (*)(W97Conn_gpiProcessConnectionManager **, s32, const char *))gpiSetError)(conn, 7, data_0211012c);
            gpiCallErrorCallback((u8 **)conn, 3, 1);
            return 0;
        }
        loop = gpiOperationsAreBlocking((u8 **)conn);
        if (loop)
            ((void (*)(u32))msleep)(10);
    } while (loop);

    if (now - o->kaTime > 120000) {
        gpiAppendStringToBuffer((s32)conn, (s32)&o->outBuf, (s32)data_02110154);
        o->kaTime = now;
    }
    return 0;
}

int gpiProcess(u8 **p, BOOL block) {
    GPIOperation *n;
    s32 *st;
    u8 *o;
    int rc;
    BOOL wait;
    s32 s;
    int r;
    o = *p;
    rc = 0;
    if (*(s32 *)(o + 0x1f4) == 1) {
        st = (s32 *)(o + 0x1f4);
        do {
            rc = gpiCheckConnect(p);
            if (rc == 0 && block && *st == 1)
                wait = TRUE;
            else
                wait = FALSE;
            if (wait)
                ((void (*)(u32))msleep)(10);
        } while (wait);
        if (rc != 0 && gpiFindOperation(p, &n, 1))
            n->result = 4;
    }
    s = *(s32 *)(o + 0x1f4);
    if (s == 3 || s == 2 || s == 5) {
        if (rc == 0)
            rc = gpiProcessConnectionManager((W97Conn_gpiProcessConnectionManager **)p);
        if (rc == 0)
            rc = gpiProcessPeers(p);
    }
    if (rc == 0)
        rc = gpiProcessSearches(p);
    for (n = *(GPIOperation **)(o + 0x5c4); n != 0;) {
        if (n->result != 0) {
            GPIOperation *t;
            gpiFailedOpCallback((Conn_020a8938 **)p, n);
            t = n;
            n = n->pnext;
            gpiRemoveOperation(p, t);
        } else {
            n = n->pnext;
        }
    }
    r = gpiProcessCallbacks(p, block);
    if (r != 0)
        return r;
    if (*(s32 *)(o + 0x5bc) != 0) {
        gpiDisconnect(p, 0);
        gpiReset((UnkStruct_020a3a3c **)p);
    }
    return rc;
}

#pragma thumb reset

