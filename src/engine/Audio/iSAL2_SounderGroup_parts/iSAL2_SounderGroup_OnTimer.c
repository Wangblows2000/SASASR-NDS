// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL2_SounderGroup.h"
#include "engine/Audio/iSAL1_PlaybackItem.h"
#include "engine/Audio/iSAL2_Noise.h"

/* Sound-group object of the 0x0205b7a0 family (C++ only): list iterator at
 * +0xac..+0xb8 (see w18/iterlist.h), per-voice parameter push inline. */

struct W87Vec { s32 x, y, z; };

struct W87Voice {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void v06(u16 v);
    virtual void v07(s32 *p);
    virtual void v08(W87Vec *a, W87Vec *b);
    virtual void v09(s32 *p);
    virtual void v0a();
    virtual void v0b(s32 *a, s32 *b);
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual s32 v17();
};

struct W87Data {
    u8 pad0[0x28];
    W87Voice *f28;
};

struct W87Node {
    W87Data *data;
    W87Node *next;
};

/* Push owner params (f30,f38,f40,f4c,f58,f5c,f60,f6e) to a voice. */
template <class T> static inline void W87Apply(T *o, W87Voice *s) {
    if (s != NULL) {
        if (o->f38 != iSAL1_PlaybackItem_GetPlaybackType((s32)s)) {
            if (s->v17() == 1) {
                s->v0e();
            }
            iSAL1_PlaybackItem_SetPlaybackType((s32)s, o->f38);
        }
        switch (o->f38) {
        case 0: {
            s32 t = o->f60;
            s->v09(&t);
            break;
        }
        case 1:
        case 2: {
            W87Vec b;
            W87Vec a;
            s32 c;
            s32 d;
            a = o->f4c;
            b = o->f40;
            s->v08(&b, &a);
            d = o->f5c;
            c = o->f58;
            s->v0b(&c, &d);
            break;
        }
        }
        s->v06(o->f6e);
        iSAL1_PlaybackItem_SetGroup((u8 *)s, o->f30);
    }
}
/* Polymorphic object with 64 vtable slots; slot N = byte offset N*4. */
#define W18_V8(a) virtual s32 v##a##0(); virtual s32 v##a##1(); virtual s32 v##a##2(); virtual s32 v##a##3(); \
    virtual s32 v##a##4(); virtual s32 v##a##5(); virtual s32 v##a##6(); virtual s32 v##a##7();
#define W18_VTABLE \
    W18_V8(0) W18_V8(1) W18_V8(2) W18_V8(3) W18_V8(4) W18_V8(5) W18_V8(6) W18_V8(7)

#pragma thumb on

struct UnkEnt_0205cb24 {
    u32 f0;
    u8 f4;
    u8 pad5[0x23];
    W87Voice *f28;
};

struct UnkNode_0205cb24 {
    UnkEnt_0205cb24 *data;
    UnkNode_0205cb24 *next;
};

struct UnkStruct_0205cb24 {
    W18_VTABLE
    u8 pad4[0x2c];
    s32 f30;
    u8 pad34[4];
    s8 f38;
    u8 pad39[7];
    W87Vec f40;
    W87Vec f4c;
    s32 f58;
    s32 f5c;
    s32 f60;
    u8 pad64[0xa];
    u16 f6e;
    u8 pad70[0xc];
    s32 f7c;
    u8 pad80[0x2c];
    s32 fac;
    UnkNode_0205cb24 *head;
    UnkNode_0205cb24 *cur;
    UnkNode_0205cb24 *prev;
    W87Voice *fbc;
    u32 fc0;
    u8 padc4[4];
    s32 fc8;
};

#define W18_ITER_T UnkStruct_0205cb24
#define W18_NODE_T UnkNode_0205cb24
#define W18_DATA_T UnkEnt_0205cb24
/* Intrusive list with embedded iterator, used by the 0x0205b7a0-family objects
 * (head at +0xb0, cur +0xb4, prev +0xb8, count/enable at +0xac).
 * Define W18_ITER_T to the owner struct type before including. */

static inline void W18Iter_Reset(W18_ITER_T *p) {
    p->cur = p->prev = p->head;
}

static inline BOOL W18Iter_IsEnd(W18_ITER_T *p) {
    return p->cur == NULL || p->fac == 0;
}

static inline BOOL W18Iter_Next(W18_ITER_T *p) {
    W18_NODE_T *n = p->cur;
    if (n == NULL) {
        return FALSE;
    }
    p->prev = n;
    p->cur = n->next;
    if (W18Iter_IsEnd(p)) {
        return FALSE;
    }
    return TRUE;
}

static inline W18_DATA_T *W18Iter_Get(W18_ITER_T *p) {
    if (p->cur == NULL) {
        W18Iter_Reset(p);
    }
    return p->cur->data;
}

extern "C" {

s32 iSAL2_SounderGroup_OnTimer(UnkStruct_0205cb24 *p) {
    ((void (*)(UnkStruct_0205cb24 *))iSAL2_Noise_OnTimer)(p);
    if (p->fc8 == 4) {
        u32 i;
        if (p->f7c == 0 || p->fbc == NULL) {
            goto end;
        }
        if (p->fbc->v17()) {
            p->fbc->v0e();
        }
        i = 0;
        W18Iter_Reset(p);
        while (W18Iter_Next(p)) {
            UnkEnt_0205cb24 *e = W18Iter_Get(p);
            if (i == p->fc0 && e != NULL && e->f28 != NULL) {
                W87Apply(p, e->f28);
                e->f28->v0d();
                p->fbc = e->f28;
                p->fc0++;
                goto end;
            }
            i++;
        }
    } else {
        if (p->f7c != 0) {
            p->v15();
        }
    }
end:
    return 0;
}

}

#pragma thumb reset
