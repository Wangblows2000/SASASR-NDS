#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiOperation.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/gp/gpiConnect.h"
#include "libs/GameSpy/gp/gpiInfo.h"
#include "libs/GameSpy/gp/gpiProfile.h"
#include "libs/GameSpy/gp/gpiUnique.h"
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/MSL/common/mem.h"

typedef struct Arg0_020a8938 Arg0_020a8938;
typedef struct Arg1_020a8938 Arg1_020a8938;
typedef struct Arg2_020a8938 Arg2_020a8938;
typedef struct Arg3_020a8938 Arg3_020a8938;
typedef struct Arg4_020a8938 Arg4_020a8938;

struct Arg0_020a8938 { s32 result; s32 profile; u8 pad[0x18]; };

struct Arg1_020a8938 { s32 result; s32 profile; };

struct Arg2_020a8938 { s32 result; u8 pad[0x200]; };

struct Arg3_020a8938 { s32 result; s32 a; s32 b; s32 c; };

struct Arg4_020a8938 { s32 result; };

/* growable text buffer used by the presence connection (0x020a3xxx-0x020a8xxx) */

#pragma thumb on

s32 gpiFailedOpCallback(Conn_020a8938 **conn, const GPIOperation *op) {
    GPICallback cb;
    Conn_020a8938 *o;
    o = *conn;
    cb = op->callback;
    s32 r;

    if (cb.callback != NULL) {
    switch (op->type) {
    case 0: {
        Arg0_020a8938 *a = ((void * (*)(u32))gsimalloc)(sizeof(Arg0_020a8938));
        if (a == NULL) {
            gpiSetErrorString((u8 *)conn, (s32)data_02110c68);
            return 1;
        }
        ((void (*)(void *, s32, u32))memset)(a, 0, sizeof(Arg0_020a8938));
        a->result = op->result;
        if (o->f5b8 == 0x201) {
            a->profile = o->f1a0;
            o->f1a0 = 0;
        }
        r = gpiAddCallback((u8 **)conn, cb, a, (u8 *)op, 0);
        if (r != 0)
            return r;
        break;
    }
    case 1: {
        Arg1_020a8938 *a = ((void * (*)(u32))gsimalloc)(sizeof(Arg1_020a8938));
        if (a == NULL) {
            gpiSetErrorString((u8 *)conn, (s32)data_02110c68);
            return 1;
        }
        __builtin__clear(a, sizeof(Arg1_020a8938));
        a->result = op->result;
        r = gpiAddCallback((u8 **)conn, cb, a, (u8 *)op, 0);
        if (r != 0)
            return r;
        break;
    }
    case 5: {
        Arg1_020a8938 *a = ((void * (*)(u32))gsimalloc)(sizeof(Arg1_020a8938));
        if (a == NULL) {
            gpiSetErrorString((u8 *)conn, (s32)data_02110c68);
            return 1;
        }
        __builtin__clear(a, sizeof(Arg1_020a8938));
        a->result = op->result;
        r = gpiAddCallback((u8 **)conn, cb, a, (u8 *)op, 0);
        if (r != 0)
            return r;
        break;
    }
    case 2: {
        Arg2_020a8938 *a = ((void * (*)(u32))gsimalloc)(sizeof(Arg2_020a8938));
        if (a == NULL) {
            gpiSetErrorString((u8 *)conn, (s32)data_02110c68);
            return 1;
        }
        ((void (*)(void *, s32, u32))memset)(a, 0, sizeof(Arg2_020a8938));
        a->result = op->result;
        r = gpiAddCallback((u8 **)conn, cb, a, (u8 *)op, 0);
        if (r != 0)
            return r;
        break;
    }
    case 3: {
        Arg3_020a8938 *a = ((void * (*)(u32))gsimalloc)(sizeof(Arg3_020a8938));
        if (a == NULL) {
            gpiSetErrorString((u8 *)conn, (s32)data_02110c68);
            return 1;
        }
        __builtin__clear(a, sizeof(Arg3_020a8938));
        a->result = op->result;
        a->c = 0;
        r = gpiAddCallback((u8 **)conn, cb, a, (u8 *)op, 0);
        if (r != 0)
            return r;
        break;
    }
    case 4: {
        Arg4_020a8938 *a = ((void * (*)(u32))gsimalloc)(sizeof(Arg4_020a8938));
        if (a == NULL) {
            gpiSetErrorString((u8 *)conn, (s32)data_02110c68);
            return 1;
        }
        __builtin__clear(a, sizeof(Arg4_020a8938));
        a->result = op->result;
        r = gpiAddCallback((u8 **)conn, cb, a, (u8 *)op, 0);
        if (r != 0)
            return r;
        break;
    }
    case 6: {
        Arg4_020a8938 *a = ((void * (*)(u32))gsimalloc)(sizeof(Arg4_020a8938));
        if (a == NULL) {
            gpiSetErrorString((u8 *)conn, (s32)data_02110c68);
            return 1;
        }
        __builtin__clear(a, sizeof(Arg4_020a8938));
        a->result = op->result;
        r = gpiAddCallback((u8 **)conn, cb, a, (u8 *)op, 0);
        if (r != 0)
            return r;
        break;
    }
    }
    }
    return 0;
}

int gpiAddOperation(u8 **p, u32 a, u32 b, GPIOperation **out, u32 c, u32 d, u32 e) {
    u8 *o = *p;
    GPIOperation *n = ((void * (*)(u32))gsimalloc)(0x24);
    if (n == 0) {
        gpiSetErrorString((u8 *)p, (s32)data_02110c68);
        return 1;
    }
    n->type = a;
    n->data = (void *)b;
    n->blocking = c;
    n->state = 0;
    if (a == 0) {
        n->id = 1;
    } else {
        n->id = (*(s32 *)(o + 0x234))++;
        if (*(s32 *)(o + 0x234) < 2)
            *(s32 *)(o + 0x234) = 2;
    }
    n->result = 0;
    n->callback.callback = d;
    n->callback.param = (void *)e;
    n->pnext = *(GPIOperation **)(o + 0x5c4);
    *(GPIOperation **)(o + 0x5c4) = n;
    *out = n;
    return 0;
}

void gpiDestroyOperation(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)p0;
    if (*(u32 *)p1 == 3) {
        s32 t1 = *(u32 *)((u8 *)p1 + 0x4);
        *(u32 *)((u8 *)t0 + 0x238) = (*(u32 *)((u8 *)t0 + 0x238) - 0x1);
        ((s32 (*)())shutdown)(*(u32 *)((u8 *)t1 + 0x4), 2, t0);
        ((s32 (*)())closesocket)(*(u32 *)((u8 *)t1 + 0x4));
        gsifree(*(u32 *)((u8 *)t1 + 0x18));
        *(u32 *)((u8 *)t1 + 0x18) = 0;
        gsifree(*(u32 *)((u8 *)t1 + 0x8));
        *(u32 *)((u8 *)t1 + 0x8) = 0;
    }
    gsifree(*(u32 *)((u8 *)p1 + 0x4));
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    gsifree((s32)p1);
}

void gpiRemoveOperation(u8 **p, GPIOperation *r) {
    u8 *o = *p;
    GPIOperation *prev = 0;
    GPIOperation *c;
    for (c = *(GPIOperation **)(o + 0x5c4); c != 0; c = c->pnext) {
        if (c == r) {
            if (prev == 0)
                *(GPIOperation **)(o + 0x5c4) = c->pnext;
            else
                prev->pnext = r->pnext;
            gpiDestroyOperation((u8 *)p, (u8 *)r);
            return;
        }
        prev = c;
    }
}

BOOL gpiFindOperation(u8 **p, GPIOperation **out, s32 id) {
    GPIOperation *c;
    for (c = *(GPIOperation **)(*p + 0x5c4); c != 0; c = c->pnext) {
        if (c->id == id) {
            if (out != 0)
                *out = c;
            return TRUE;
        }
    }
    if (out != 0)
        *out = 0;
    return FALSE;
}

BOOL gpiOperationsAreBlocking(u8 **p) {
    GPIOperation *c;
    for (c = *(GPIOperation **)(*p + 0x5c4); c != 0; c = c->pnext) {
        if (c->blocking != 0 && c->type != 3)
            return TRUE;
    }
    return FALSE;
}

int gpiProcessOperation(void *p, GPIOperation *r, int a2) {
    int ret = 0;
    switch (r->type) {
    case 0:
        ret = gpiProcessConnect(p, r, (char *)a2);
        break;
    case 1:
        ret = gpiProcessNewProfile(p, r, (const char *)a2);
        break;
    case 5:
        ret = gpiProcessDeleteProfile(p, r, (const char *)a2);
        break;
    case 2:
        ret = gpiProcessGetInfo(p, r, (char *)a2);
        break;
    case 4:
        ret = gpiProcessRegisterUniqueNick(p, r, (const char *)a2);
        break;
    case 6:
        ret = gpiProcessRegisterCdKey(p, r, (const char *)a2);
        break;
    default:
        gsDebugFormat(1, 4, 1, data_02110c78, r->type);
        break;
    }
    if (ret != 0)
        r->result = ret;
    return ret;
}

#pragma thumb reset

