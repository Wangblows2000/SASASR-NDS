// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL2_SounderGroup.h"
#include "engine/Audio/AudioMemory.h"
#include "engine/Audio/iSAL1_PlaybackItem.h"
#include "engine/Audio/iSAL2_Noise.h"
#include "engine/Audio/types.h"

typedef struct UnkNode_0205c490 UnkNode_0205c490;
typedef struct UnkNode_0205c524 UnkNode_0205c524;
typedef struct UnkStruct_0205d378_iSAL2_SounderGroup_PlayRandom UnkStruct_0205d378_iSAL2_SounderGroup_PlayRandom;
typedef struct UnkStruct_0205d814_iSAL2_SounderGroup_PlayChain UnkStruct_0205d814_iSAL2_SounderGroup_PlayChain;
typedef struct UnkStruct_0205d940 UnkStruct_0205d940;
typedef struct UnkStruct_0205db00 UnkStruct_0205db00;
typedef struct UnkStruct_0210a224 UnkStruct_0210a224;

struct UnkStruct_0210a224 {
    u8 pad0[0x18];
    void *f18;
};

struct UnkNode_0205c524 {
    u8 pad0[4];
    struct UnkNode_0205c524 *next;
};

struct UnkNode_0205c490 {
    u8 pad0[4];
    struct UnkNode_0205c490 *next;
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

UnkStruct_0205c434 *iSAL2_SounderGroup_ctor(UnkStruct_0205c434 *p, s32 name, s32 manager) {
    ((void (*)(UnkStruct_0205c434 *, s32, s32))iSAL2_Noise_ctor)(p, name, manager);
    p->vtbl = iSAL2_SounderGroup_vtable;
    p->fb0 = (UnkSub_0205c434 *)((void * (*)(u32, u32, u32))Audio_Alloc)(8, 1, 0);
    p->fb0->f4 = 0;
    p->fb4 = 0;
    p->fac = 0;
    p->f28 = (*(UnkStruct_0210a224 *)sSounderGroupStatics).f18;
    p->fc8 = 2;
    p->fbc = 0;
    p->fc0 = 1;
    p->fcc = 0;
    return p;
}

static inline void Reset_0205c490(iSAL2_SounderGroup *p) {
    p->unk_b4 = p->unk_b8 = p->unk_b0;
}

static inline BOOL IsEnd_0205c490(iSAL2_SounderGroup *p) {
    return p->unk_b4 == NULL || p->unk_ac == 0;
}

static inline BOOL Next_0205c490(iSAL2_SounderGroup *p) {
    UnkNode_0205c490 *n = (UnkNode_0205c490 *)p->unk_b4;
    if (n == NULL) {
        return FALSE;
    }
    p->unk_b8 = n;
    p->unk_b4 = n->next;
    if (IsEnd_0205c490(p)) {
        return FALSE;
    }
    return TRUE;
}

iSAL2_SounderGroup *iSAL2_SounderGroup_dtor(iSAL2_SounderGroup *p) {
    UnkNode_0205c490 *n;
    p->base.base.vtable = (void **)iSAL2_SounderGroup_vtable;
    Reset_0205c490(p);
    while (Next_0205c490(p)) {
        if (p->unk_b4 == NULL) {
            Reset_0205c490(p);
        }
    }
    for (n = (UnkNode_0205c490 *)p->unk_b0; n != NULL; n = n->next) {
    }
    iSAL2_Noise_dtorBase((u8 *)p);
    return p;
}

static inline void Reset_0205c524(iSAL2_SounderGroup *p) {
    p->unk_b4 = p->unk_b8 = p->unk_b0;
}

static inline BOOL IsEnd_0205c524(iSAL2_SounderGroup *p) {
    return p->unk_b4 == NULL || p->unk_ac == 0;
}

static inline BOOL Next_0205c524(iSAL2_SounderGroup *p) {
    UnkNode_0205c524 *n = (UnkNode_0205c524 *)p->unk_b4;
    if (n == NULL) {
        return FALSE;
    }
    p->unk_b8 = n;
    p->unk_b4 = n->next;
    if (IsEnd_0205c524(p)) {
        return FALSE;
    }
    return TRUE;
}

iSAL2_SounderGroup *iSAL2_SounderGroup_deletingDtor(iSAL2_SounderGroup *p) {
    UnkNode_0205c524 *n;
    p->base.base.vtable = (void **)iSAL2_SounderGroup_vtable;
    Reset_0205c524(p);
    while (Next_0205c524(p)) {
        if (p->unk_b4 == NULL) {
            Reset_0205c524(p);
        }
    }
    for (n = (UnkNode_0205c524 *)p->unk_b0; n != NULL; n = n->next) {
    }
    iSAL2_Noise_dtorBase((u8 *)p);
    _ZdlPv(p);
    return p;
}

BOOL iSAL2_SounderGroup_SetPerfType(UnkStruct_0205c5c0 *p, s32 v) {
    switch (p->f7c) {
    case 0:
        break;
    case 1:
    case 2:
        return TRUE;
    }
    if (v == p->fc8) {
        return FALSE;
    }
    p->fc8 = v;
    switch (v) {
    case 4:
        p->fbc = 0;
        p->fc0.i = 0;
        break;
    case 3:
        p->fbc = 0;
        p->fc0.b = 0;
        break;
    case 1:
        p->fbc = 1;
        p->fc0.r.x = 1;
        p->fc0.r.v = -1;
        p->fc0.r.y = 100;
        break;
    case 2:
        p->fbc = 0;
        p->fc0.b = 1;
        break;
    case 0:
        p->fbc = 0;
        p->fc0.pr.a = 0x0ffff000;
        p->fc0.pr.b = 0;
        break;
    case 5:
        p->fc0.i = 0;
        p->fbc = 0;
        break;
    }
    return FALSE;
}

struct UnkEnt_0205c674 {
    UnkEnt_0205c674() {}
    void *operator new(__SIZE_TYPE__ sz) { return ((void * (*)(u32, u32, u32))Audio_Alloc)(sz, 1, 0); }
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    u8 f24;
    u8 pad25[3];
    void *f28;
};

struct UnkNode_0205c674 {
    UnkEnt_0205c674 *data;
    UnkNode_0205c674 *next;
};

struct UnkStruct_0205c674 {
    u8 pad0[0xac];
    u32 fac;
    UnkNode_0205c674 *head;
    UnkNode_0205c674 *cur;
    UnkNode_0205c674 *prev;
    u8 padbc[0xc];
    u32 fc8;
};

#define W18_ITER_T UnkStruct_0205c674
#define W18_NODE_T UnkNode_0205c674
#define W18_DATA_T UnkEnt_0205c674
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

s32 iSAL2_SounderGroup_AddEntry(UnkStruct_0205c674 *o, void *data, s32 pos) {
    UnkEnt_0205c674 *e;
    UnkNode_0205c674 *n;
    UnkNode_0205c674 *p;
    s32 i;

    if (data == NULL) {
        return 1;
    }
    e = new UnkEnt_0205c674;
    if (e == 0) {
        return 1;
    }
    e->f28 = data;
    switch (o->fc8) {
    case 3:
        e->f0 = 0;
        *(u8 *)&e->f4 = 0;
        break;
    case 1:
        e->f0 = 100;
        *(u8 *)&e->f4 = 0;
        break;
    case 0:
        e->f0 = 0;
        e->f4 = 0x3e8000;
        e->f8 = 0x7d0000;
        e->fc = 0xbb8000;
        e->f10 = 0;
        e->f14 = 0x1000;
        e->f18 = 0x1000;
        e->f1c = 0;
        e->f24 = 1;
        e->f20 = 0xbb8000 / 2;
        break;
    case 2:
    case 4:
    case 5:
        break;
    }
    if (pos == -1) {
        n = (UnkNode_0205c674 *)((void * (*)(u32, u32, u32))Audio_Alloc)(8, 1, 0);
        n->data = e;
        n->next = o->head->next;
        o->head->next = n;
        o->fac++;
    } else if (pos == 0x7fffffff) {
        n = (UnkNode_0205c674 *)((void * (*)(u32, u32, u32))Audio_Alloc)(8, 1, 0);
        n->data = e;
        p = o->head;
        while (p->next != NULL) {
            p = p->next;
        }
        p->next = n;
        n->next = 0;
        o->fac++;
    } else {
        i = 0;
        W18Iter_Reset(o);
        while (W18Iter_Next(o)) {
            W18Iter_Get(o);
            if (i == pos) {
                n = (UnkNode_0205c674 *)((void * (*)(u32, u32, u32))Audio_Alloc)(8, 1, 0);
                n->data = e;
                if (o->cur != NULL) {
                    n->next = o->cur->next;
                    o->cur->next = n;
                } else {
                    n->next = 0;
                    o->prev->next = n;
                }
                o->fac++;
                return 0;
            }
            i++;
        }
        return 1;
    }
    return 0;
}

}

#pragma thumb reset

/* Sound-group object of the 0x0205b7a0 family (C++ only): list iterator at
 * +0xac..+0xb8 (see w18/iterlist.h), per-voice parameter push inline. */

struct W87Voice {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void v06(u16 v);
    virtual void v07(s32 *p);
    virtual void v08(Fx32Vec *a, Fx32Vec *b);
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

struct W87Data_iSAL2_SounderGroup_Play {
    u8 pad0[0x28];
    W87Voice *f28;
};

struct W87Node_iSAL2_SounderGroup_Play {
    W87Data_iSAL2_SounderGroup_Play *data;
    W87Node_iSAL2_SounderGroup_Play *next;
};

/* Push owner params (f30,f38,f40,f4c,f58,f5c,f60,f6e) to a voice. */
template <class T> static inline void W87Apply(T *o, W87Voice *s) {
    if (s != NULL) {
        if (o->f38 != iSAL1_PlaybackItem_GetPlaybackType((s32)s)) {
            if (s->v17() == 1) {
                s->v0e();
            }
            iSAL1_PlaybackItem_SetPlaybackType(s, o->f38);
        }
        switch (o->f38) {
        case 0: {
            s32 t = o->f60;
            s->v09(&t);
            break;
        }
        case 1:
        case 2: {
            Fx32Vec b;
            Fx32Vec a;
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
        iSAL1_PlaybackItem_SetGroup(s, o->f30);
    }
}

#pragma thumb on

struct UnkVoice_0205c810 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c();
    virtual s32 v0d();
};

struct UnkEnt_0205c810_iSAL2_SounderGroup_Play {
    u32 f0;
    u8 f4;
    u8 pad5[0x23];
    W87Voice *f28;
};

struct UnkNode_0205c810_iSAL2_SounderGroup_Play {
    UnkEnt_0205c810_iSAL2_SounderGroup_Play *data;
    UnkNode_0205c810_iSAL2_SounderGroup_Play *next;
};

struct UnkStruct_0205c810_iSAL2_SounderGroup_Play {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[4];
    s8 f38;
    u8 pad39[7];
    Fx32Vec f40;
    Fx32Vec f4c;
    s32 f58;
    s32 f5c;
    s32 f60;
    u8 pad64[0xa];
    u16 f6e;
    u8 pad70[0x3c];
    u32 fac;
    UnkNode_0205c810_iSAL2_SounderGroup_Play *head;
    UnkNode_0205c810_iSAL2_SounderGroup_Play *cur;
    UnkNode_0205c810_iSAL2_SounderGroup_Play *prev;
    u32 fbc;
    u8 fc0;
    u8 padc1[7];
    s32 fc8;
    u8 fcc;
};

#define W18_ITER_T_iSAL2_SounderGroup_Play UnkStruct_0205c810_iSAL2_SounderGroup_Play
#define W18_NODE_T_iSAL2_SounderGroup_Play UnkNode_0205c810_iSAL2_SounderGroup_Play
#define W18_DATA_T_iSAL2_SounderGroup_Play UnkEnt_0205c810_iSAL2_SounderGroup_Play
/* Intrusive list with embedded iterator, used by the 0x0205b7a0-family objects
 * (head at +0xb0, cur +0xb4, prev +0xb8, count/enable at +0xac).
 * Define W18_ITER_T_iSAL2_SounderGroup_Play to the owner struct type before including. */

static inline void Apply_0205c810(UnkStruct_0205c810_iSAL2_SounderGroup_Play *o, W87Voice *s) {
    Fx32Vec a;
    Fx32Vec b;
    s32 d;
    s32 c;
    s32 t;
    if (s != NULL) {
        if (o->f38 != iSAL1_PlaybackItem_GetPlaybackType((s32)s)) {
            if (s->v17() == 1) {
                s->v0e();
            }
            iSAL1_PlaybackItem_SetPlaybackType((s32)s, o->f38);
        }
        switch (o->f38) {
        case 0:
            t = o->f60;
            s->v09(&t);
            break;
        case 1:
        case 2:
            a = o->f4c;
            b = o->f40;
            s->v08(&b, &a);
            d = o->f5c;
            c = o->f58;
            s->v0b(&c, &d);
            break;
        }
        s->v06(o->f6e);
        iSAL1_PlaybackItem_SetGroup((u8 *)s, o->f30);
    }
}

extern "C" {

s32 iSAL2_SounderGroup_Play(UnkStruct_0205c810_iSAL2_SounderGroup_Play *p) {
    p->fcc = 0;
    if (iSAL2_Noise_Play((u8 *)p)) {
        return 1;
    }
    if (p->fac == 0) {
        return 1;
    }
    switch (p->fc8) {
    case 4:
        return iSAL2_SounderGroup_PlayChain((UnkStruct_0205d814_iSAL2_SounderGroup_PlayChain *)p);
    case 3:
        W18Iter_Reset((UnkStruct_0205c674 *)p);
        while (W18Iter_Next((UnkStruct_0205c674 *)p)) {
            UnkEnt_0205c810_iSAL2_SounderGroup_Play *e = (UnkEnt_0205c810_iSAL2_SounderGroup_Play *)W18Iter_Get((UnkStruct_0205c674 *)p);
            if (e != NULL) {
                e->f4 = 0;
                if (e->f0 == 0) {
                    Apply_0205c810(p, e->f28);
                    e->f28->v0d();
                    e->f4 = 1;
                }
            }
        }
        p->fbc = 0;
        p->fc0 = 1;
        return 0;
    case 1:
        return iSAL2_SounderGroup_PlayRandom((UnkStruct_0205d378_iSAL2_SounderGroup_PlayRandom *)p);
    case 2: {
        u32 i;
        u32 idx;
        if (p->fbc >= p->fac) {
            p->fbc = 0;
        }
        idx = p->fbc;
        i = 0;
        W18Iter_Reset((UnkStruct_0205c674 *)p);
        while (W18Iter_Next((UnkStruct_0205c674 *)p)) {
            UnkEnt_0205c810_iSAL2_SounderGroup_Play *e = (UnkEnt_0205c810_iSAL2_SounderGroup_Play *)W18Iter_Get((UnkStruct_0205c674 *)p);
            if (i == idx && e != NULL) {
                p->fbc++;
                Apply_0205c810(p, e->f28);
                return ((UnkVoice_0205c810 *)e->f28)->v0d();
            }
            i++;
        }
        return 1;
    }
    case 5:
        return iSAL2_SounderGroup_PlayIndex((UnkStruct_0205d940 *)p);
    case 0:
        return iSAL2_SounderGroup_UpdateXfade((UnkStruct_0205db00 *)p, 0);
    }
    return 0;
}

}

#pragma thumb reset

