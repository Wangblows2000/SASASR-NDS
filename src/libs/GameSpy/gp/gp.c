#include <nitro/types.h>
#include "libs/GameSpy/gp/gp.h"
#include "libs/GameSpy/common/gsAvailable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gpi.h"
#include "libs/GameSpy/gp/gpiBuddy.h"
#include "libs/GameSpy/gp/gpiBuffer.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/gp/gpiConnect.h"
#include "libs/GameSpy/gp/gpiInfo.h"
#include "libs/GameSpy/gp/gpiProfile.h"
#include "libs/GameSpy/gp/gpiSearch.h"
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"

typedef struct E_020a3480 E_020a3480;
typedef struct Item_020a3588 Item_020a3588;

struct Item_020a3588 {
    u8 pad[8];
    s32 *a;
    s32 *b;
};

struct E_020a3480 {
    s32 f0;
    u8 pad4[4];
    GPIBuddyStatus *b;
    GPIBuddyStatusInfo *c;
};

#pragma thumb on

int gpInitialize(void *p, int a1, int a2, int a3) {
    if (__GSIACResult != 1)
        return 2;
    if (p == 0)
        return 2;
    return gpiInitialize(p, a1, a2, a3);
}

void gpDestroy(u8 *p0) {
    if ((s32)p0 != 0) {
        s32 t0 = *(u32 *)p0;
        if (t0 != 0) {
            ((s32 (*)())gpiDestroy)(p0, t0);
        }
    }
}

int gpProcess(u8 **p) {
    if (p == 0 || *p == 0)
        return 2;
    if (*(u32 *)(*p + 0x108) != 0)
        return 0;
    return gpiProcess(p, 0);
}

int gpSetCallback(u8 **p, u32 idx, u32 a, u32 b) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (idx >= 9) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ff38);
        return 2;
    }
    ((GPICallback *)(o + 0x1a8))[idx].callback = a;
    ((GPICallback *)(o + 0x1a8))[idx].param = (void *)b;
    return 0;
}

int gpConnectPreAuthenticatedA(u8 **p, const char *s1, const char *s2, int a3, int a4, Cb_020a3070 cb, void *ud) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (s1 == 0 || s1[0] == 0)
        return 2;
    if (s2 == 0 || s2[0] == 0)
        return 2;
    if (cb == 0) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ff48);
        return 2;
    }
    if (*(u32 *)(o + 0x108) != 0) {
        Res_020a3070 r = {0};
        cb(p, &r, ud);
        return 0;
    }
    return gpiConnect(p, data_0210ff58, data_0210ff58, data_0210ff58, data_0210ff58,
                         s1, s2, 0, a3, 0, a4, (s32)cb, (s32)ud);
}

void gpDisconnect(u8 *p0) {
    if ((s32)p0 != 0) {
        s32 t0 = *(u32 *)p0;
        if (t0 != 0) {
            if (*(u32 *)((u8 *)t0 + 0x108) == 0) {
                ((s32 (*)())gpiDisconnect)(p0, 1, t0);
                gpiReset((UnkStruct_020a3a3c **)p0);
            }
        }
    }
}

int gpProfileSearchA(u8 **p, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  Cb_020a313c cb, void *ud) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (cb == 0) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ff48);
        return 2;
    }
    if (*(u32 *)(o + 0x108) != 0) {
        Res_020a313c r = {0};
        r.c = 0x601;
        cb(p, &r, ud);
        return 0;
    }
    return gpiProfileSearch(p, (const char *)a1, (const char *)a2, (const char *)a3, (const char *)a4, (const char *)a5, a6, 0, a7, (s32)cb, (s32)ud);
}

int gpGetInfo(u8 **p, int a1, int a2, int a3, Cb_020a31b0 cb, void *ud) {
    u8 *o;
    if (p == 0 || (o = *p) == 0 || a1 == 0)
        return 2;
    if (cb == 0) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ff48);
        return 2;
    }
    if (*(u32 *)(o + 0x108) != 0) {
        Res_020a31b0 r = {0};
        cb(p, &r, ud);
        return 0;
    }
    if (*(u32 *)(o + 0x1f4) == 4) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ff5c);
        return 2;
    }
    return gpiGetInfo(p, a1, a2, a3, (u32)cb, (u32)ud);
}

int gpSetInfosA(u8 **p, int a1, int a2) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0)
        return 0;
    if (*(u32 *)(o + 0x1f4) == 4) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ff5c);
        return 2;
    }
    return gpiSetInfos((W97Conn_gpiSetInfos **)p, a1, (const char *)a2);
}

int gpSendBuddyRequestA(u8 **p, u32 a1, const char *path) {
    char buf[0x401];
    u8 *o;
    int i;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0)
        return 0;
    if (*(u32 *)(o + 0x1f4) == 4) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ff5c);
        return 2;
    }
    if (path == 0) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ff8c);
        return 2;
    }
    ((void (*)(char *, const char *, u32))strzcpy)(buf, path, 0x401);
    for (i = 0; buf[i] != 0; i++) {
        if (buf[i] == '\\')
            buf[i] = '/';
    }
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_0210ff9c);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_0210ffa8);
    gpiAppendIntToBuffer(p, o + 0x210, *(u32 *)(o + 0x198));
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_0210ffb4);
    gpiAppendIntToBuffer(p, o + 0x210, a1);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_0210ffc4);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)buf);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_0210ffd0);
    return 0;
}

int gpAuthBuddyRequest(u8 **p, int a1) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0)
        return 0;
    if (*(u32 *)(o + 0x1f4) == 4) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ff5c);
        return 2;
    }
    return gpiAuthBuddyRequest(p, a1);
}

int gpDenyBuddyRequest(u8 **p, int a1) {
    u8 *o;
    GPIProfile *it;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0)
        return 0;
    if (*(u32 *)(o + 0x1f4) == 4) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ff5c);
        return 2;
    }
    if (!gpiGetProfile((W36Obj *)p, a1, (void **)&it))
        return 0;
    it->requestCount--;
    if (*(u32 *)(o + 0x100) == 0 && it->requestCount <= 0) {
        gsifree((s32)it->authSig);
        it->authSig = 0;
        if (gpiCanFreeProfile((u8 *)it))
            gpiRemoveProfile((u8 *)p, (s32)it);
    }
    return 0;
}

int gpGetNumBuddies(u8 **p, u32 *out) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0) {
        *out = 0;
        return 0;
    }
    *out = *(u32 *)(o + 0x5d0);
    return 0;
}

int gpGetBuddyStatus(u8 **p, s32 idx, GPBuddyStatus *out) {
    u8 *o;
    E_020a3480 *e;
    s32 n;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0) {
        ((void (*)(void *, int, u32))memset)(out, 0, sizeof(GPBuddyStatus));
        return 0;
    }
    if (out == 0) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ffd8);
        return 2;
    }
    n = *(s32 *)(o + 0x5d0);
    if (idx < 0 || idx >= n) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ffe8);
        return 2;
    }
    e = gpiFindBuddy(p, idx);
    if (e == 0) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ffe8);
        return 2;
    }
    if (e->c != 0 && e->c->statusState == 0) {
        out->profile = e->f0;
        out->status = e->c->statusState;
        out->statusString[0] = 0;
        out->locationString[0] = 0;
        out->ip = e->c->buddyIp;
        out->port = e->c->buddyPort;
        out->unk_210 = e->c->quietModeFlags;
    } else {
        out->profile = e->f0;
        out->status = e->b->status;
        if (e->b->statusString != 0)
            strzcpy((s32)out->statusString, (s32)e->b->statusString, 0x100);
        else
            out->statusString[0] = 0;
        if (e->b->locationString != 0)
            strzcpy((s32)out->locationString, (s32)e->b->locationString, 0x100);
        else
            out->locationString[0] = 0;
        out->ip = e->b->ip;
        out->port = e->b->port;
        out->unk_210 = e->b->quietModeFlags;
    }
    return 0;
}

int gpGetBuddyIndex(u8 **p, int a1, s32 *out) {
    u8 *o;
    Item_020a3588 *it;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0) {
        *out = 0;
        return 0;
    }
    if (gpiGetProfile((W36Obj *)p, a1, (void **)&it) && it->a != 0)
        *out = *it->a;
    else if (gpiGetProfile((W36Obj *)p, a1, (void **)&it) && it->b != 0)
        *out = *it->b;
    else
        *out = -1;
    return 0;
}

BOOL gpIsBuddy(u8 **p, int a1) {
    u8 *o;
    GPIProfile *it;
    if (p == 0 || (o = *p) == 0)
        return FALSE;
    if (*(u32 *)(o + 0x108) != 0)
        return FALSE;
    if (gpiGetProfile((W36Obj *)p, a1, (void **)&it) && it->buddyStatus != 0)
        return TRUE;
    if (gpiGetProfile((W36Obj *)p, a1, (void **)&it) && it->buddyStatusInfo != 0)
        return TRUE;
    return FALSE;
}

int gpDeleteBuddy(u8 **p, int a1) {
    u8 *o;
    int r;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0)
        return 0;
    if (*(u32 *)(o + 0x1f4) == 4) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ff5c);
        return 2;
    }
    r = gpiDeleteBuddy(p, a1, 1);
    if (r == 0)
        return 0;
    return r;
}

s32 gpSetStatusA(UnkStruct_020a368c **conn, u32 id, const char *name, const char *pass) {
    char nameBuf[0x100];
    char passBuf[0x100];
    UnkStruct_020a368c *g;
    s32 i;

    if (conn == NULL || (g = *conn) == NULL) {
        return 2;
    }
    if (g->busy != 0) {
        return 0;
    }
    if (g->state == 4) {
        gpiSetErrorString((u8 *)conn, (s32)data_0210ff5c);
        return 2;
    }
    if (name == NULL) {
        gpiSetErrorString((u8 *)conn, (s32)data_0210fff8);
        return 2;
    }
    if (pass == NULL) {
        gpiSetErrorString((u8 *)conn, (s32)data_02110010);
        return 2;
    }
    ((void (*)(char *, const char *, u32))strzcpy)(nameBuf, name, 0x100);
    for (i = 0; nameBuf[i] != 0; i++) {
        if (nameBuf[i] == '\\') {
            nameBuf[i] = '/';
        }
    }
    ((void (*)(char *, const char *, u32))strzcpy)(passBuf, pass, 0x100);
    for (i = 0; passBuf[i] != 0; i++) {
        if (passBuf[i] == '\\') {
            passBuf[i] = '/';
        }
    }
    if (id == g->id && strcmp(nameBuf, g->name) == 0 && strcmp(passBuf, g->pass) == 0) {
        return 0;
    }
    g->id = id;
    ((void (*)(char *, const char *, u32))strzcpy)(g->name, nameBuf, 0x100);
    ((void (*)(char *, const char *, u32))strzcpy)(g->pass, passBuf, 0x100);
    ((s32 (*)(UnkStruct_020a368c **, void *, const char *))gpiAppendStringToBuffer)(conn, g->out, data_02110028);
    gpiAppendIntToBuffer(conn, g->out, id);
    ((s32 (*)(UnkStruct_020a368c **, void *, const char *))gpiAppendStringToBuffer)(conn, g->out, data_0210ffa8);
    gpiAppendIntToBuffer(conn, g->out, g->unk198);
    ((s32 (*)(UnkStruct_020a368c **, void *, const char *))gpiAppendStringToBuffer)(conn, g->out, data_02110034);
    ((s32 (*)(UnkStruct_020a368c **, void *, const char *))gpiAppendStringToBuffer)(conn, g->out, nameBuf);
    ((s32 (*)(UnkStruct_020a368c **, void *, const char *))gpiAppendStringToBuffer)(conn, g->out, data_02110044);
    ((s32 (*)(UnkStruct_020a368c **, void *, const char *))gpiAppendStringToBuffer)(conn, g->out, passBuf);
    ((s32 (*)(UnkStruct_020a368c **, void *, const char *))gpiAppendStringToBuffer)(conn, g->out, data_0210ffd0);
    return 0;
}

int gpSendBuddyMessageA(u8 **p, int a1, int a2) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0)
        return 0;
    if (*(u32 *)(o + 0x1f4) == 4) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ff5c);
        return 2;
    }
    if (a2 == 0) {
        gpiSetErrorString((u8 *)p, (s32)data_02110050);
        return 2;
    }
    return gpiSendBuddyMessage(p, a1, 1, a2, 0, 0);
}

int gpGetReverseBuddiesList(u8 **p, int a1, int a2, int a3, Cb_020a38b0 cb, void *ud) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (cb == 0) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ff48);
        return 2;
    }
    if (*(u32 *)(o + 0x1f4) == 4) {
        gpiSetErrorString((u8 *)p, (s32)data_0210ff5c);
        return 2;
    }
    if (*(u32 *)(o + 0x108) != 0) {
        Res_020a38b0 r = {0};
        cb(p, &r, ud);
        return 0;
    }
    return gpiOthersList(p, a1, a2, a3, (u32)cb, (u32)ud);
}

#pragma thumb reset

