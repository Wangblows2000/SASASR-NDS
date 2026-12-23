#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gpiBuddy.h"
#include "libs/GameSpy/gp/gpiUtility.h"

typedef struct A_020a5e7c A_020a5e7c;
typedef struct C_020a5e7c C_020a5e7c;
typedef struct Ctx_020a5dac Ctx_020a5dac;
typedef struct D_020a5e7c D_020a5e7c;

struct A_020a5e7c {
    u8 pad0[8];
    void *f8;
    void *fc;
    void *f10;
};

struct C_020a5e7c {
    u8 pad0[4];
    s32 n;
    void **a;
};

struct D_020a5e7c {
    u8 pad0[4];
    void **a;
    void **b;
    s32 n;
};

struct Ctx_020a5dac {
    u32 a;
    u32 b;
    void *o;
    s32 type;
};

#pragma thumb on

void gpiCallErrorCallback(u8 **p, u32 a, s32 type) {
    u8 *o = *p;
    GPICallback h;
    Ctx_020a5dac *c;
    if (type == 1)
        *(u32 *)(o + 0x5bc) = 1;
    h = *(GPICallback *)(o + 0x1a8);
    if (h.callback != 0) {
        c = ((void * (*)(u32))gsimalloc)(0x10);
        if (c != 0) {
            c->a = a;
            c->type = type;
            c->b = *(u32 *)(o + 0x5b8);
            c->o = o;
        }
        gpiAddCallback(p, h, c, 0, 1);
    }
}

int gpiAddCallback(u8 **p, GPICallback h, void *ctx, u8 *it, s32 type) {
    u8 *o = *p;
    GPICallbackData *n = ((void * (*)(u32))gsimalloc)(0x18);
    if (n == 0) {
        gpiSetErrorString((u8 *)p, (s32)data_02110438);
        return 1;
    }
    n->callback = h;
    n->arg = ctx;
    n->operationID = it ? *(u32 *)(it + 0x18) : 0;
    n->type = type;
    n->pnext = 0;
    if (*(GPICallbackData **)(o + 0x5d8) == 0)
        *(GPICallbackData **)(o + 0x5d8) = n;
    if (*(GPICallbackData **)(o + 0x5dc) != 0)
        (*(GPICallbackData **)(o + 0x5dc))->pnext = n;
    *(GPICallbackData **)(o + 0x5dc) = n;
    return 0;
}

void gpiCallCallback(u8 **p, GPICallbackData *m) {
    s32 t;
    s32 i;
    m->callback.callback(p, m->arg, m->callback.param);
    t = m->type;
    if (t == 2) {
        gsifree((s32)((A_020a5e7c *)m->arg)->f8);
        ((A_020a5e7c *)m->arg)->f8 = 0;
    } else if (t == 0xb) {
        gsifree((s32)((A_020a5e7c *)m->arg)->f8);
        ((A_020a5e7c *)m->arg)->f8 = 0;
    } else if (t == 3) {
        GPGetUserNicksResponseArg *q = m->arg;
        for (i = 0; i < q->numNicks; i++) {
            gsifree((s32)q->nicks[i]);
            q->nicks[i] = 0;
            gsifree((s32)q->uniquenicks[i]);
            q->uniquenicks[i] = 0;
        }
        gsifree((s32)q->nicks);
        q->nicks = 0;
        gsifree((s32)q->uniquenicks);
        q->uniquenicks = 0;
    } else if (t == 4) {
        A_020a5e7c *q = m->arg;
        gsifree((s32)q->fc);
        q->fc = 0;
    } else if (t == 7) {
        A_020a5e7c *q = m->arg;
        if (q->f10 != 0) {
            gsifree((s32)q->f10);
            q->f10 = 0;
        }
    } else if (t == 8) {
        A_020a5e7c *q = m->arg;
        if (q->f8 != 0) {
            gsifree((s32)q->f8);
            q->f8 = 0;
        }
    } else if (t == 9) {
        s32 j;
        C_020a5e7c *q = m->arg;
        for (j = 0; j < q->n; j++) {
            gsifree((s32)q->a[j]);
            q->a[j] = 0;
        }
        gsifree((s32)q->a);
        q->a = 0;
    } else if (t == 0xc) {
        gpiDeleteBuddy(p, *(u32 *)m->arg, 0);
    } else if (t == 0xd) {
        A_020a5e7c *q = m->arg;
        if (q->f8 != 0) {
            gsifree((s32)q->f8);
            q->f8 = 0;
        }
    } else if (t == 0xe) {
        D_020a5e7c *q = m->arg;
        if (q->n != 0) {
            for (i = 0; i < q->n; i++) {
                gsifree((s32)q->a[i]);
                q->a[i] = 0;
                gsifree((s32)q->b[i]);
                q->b[i] = 0;
            }
            gsifree((s32)q->a);
            q->a = 0;
            gsifree((s32)q->b);
            q->b = 0;
        }
    }
    gsifree((s32)m->arg);
    m->arg = 0;
    gsifree((s32)m);
}

#define HEAD(o) (((GPICallbackData **)((o) + 0x5d8))[0])
#define TAIL(o) (((GPICallbackData **)((o) + 0x5d8))[1])

int gpiProcessCallbacks(u8 **p, u32 id) {
    u8 *o = *p;
    GPICallbackData *n;
    GPICallbackData *next;
    if (id != 0) {
        GPICallbackData *prev = 0;
        GPICallbackData *head = HEAD(o);
        GPICallbackData *tail = TAIL(o);
        HEAD(o) = 0;
        TAIL(o) = 0;
        for (n = head; n != 0; n = next) {
            next = n->pnext;
            if (n->operationID == id || n->type == 1) {
                if (prev != 0)
                    prev->pnext = next;
                else
                    head = next;
                if (tail == n)
                    tail = prev;
                gpiCallCallback(p, n);
            } else {
                prev = n;
            }
        }
        if (HEAD(o) != 0) {
            TAIL(o)->pnext = head;
            TAIL(o) = tail;
        } else {
            HEAD(o) = head;
            TAIL(o) = tail;
        }
        return 0;
    }
    while ((n = HEAD(o)) != 0) {
        HEAD(o) = 0;
        TAIL(o) = 0;
        while (n != 0) {
            next = n->pnext;
            gpiCallCallback(p, n);
            n = next;
        }
    }
    return 0;
}

#pragma thumb reset

