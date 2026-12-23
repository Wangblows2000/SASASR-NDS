// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL2_SounderGroup.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Audio/iSAL1_PlaybackItem.h"
#include "engine/Audio/iSAL2_Noise.h"
#include "engine/Audio/iSAL2_Sounder.h"
#include "engine/Audio/types.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma thumb on

struct UnkObj_0205d13c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual BOOL v23();
};

struct UnkData_0205d13c_iSAL2_SounderGroup_IsPlaying {
    u8 pad0[0x28];
    UnkObj_0205d13c *f28;
};

struct UnkNode_0205d13c_iSAL2_SounderGroup_IsPlaying {
    UnkData_0205d13c_iSAL2_SounderGroup_IsPlaying *data;
    UnkNode_0205d13c_iSAL2_SounderGroup_IsPlaying *next;
};

struct UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying {
    u8 pad0[0x7c];
    s32 f7c;
    u8 pad80[0xa9 - 0x80];
    u8 fa9;
    u8 pad_aa[0xac - 0xaa];
    u32 fac;
    UnkNode_0205d13c_iSAL2_SounderGroup_IsPlaying *head;
    UnkNode_0205d13c_iSAL2_SounderGroup_IsPlaying *cur;
    UnkNode_0205d13c_iSAL2_SounderGroup_IsPlaying *prev;
    s32 fbc;
    u8 fc0;
    u8 pad_c1[0xc8 - 0xc1];
    s32 fc8;
};

#define W18_ITER_T UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying
#define W18_NODE_T UnkNode_0205d13c_iSAL2_SounderGroup_IsPlaying
#define W18_DATA_T UnkData_0205d13c_iSAL2_SounderGroup_IsPlaying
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

BOOL iSAL2_SounderGroup_IsPlaying(UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *p) {
    if (p->f7c == 1) {
        if (p->fa9 == 1) {
            return TRUE;
        }
        if (p->fc8 == 3 && p->fc0 == 1) {
            return TRUE;
        }
        W18Iter_Reset(p);
        while (W18Iter_Next(p)) {
            UnkData_0205d13c_iSAL2_SounderGroup_IsPlaying *d = W18Iter_Get(p);
            if (d != NULL && d->f28 != NULL && d->f28->v23()) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

}

BOOL iSAL2_SounderGroup_SetParameter(s32 p0, s32 p1, u32 *p2) {
    u32 t = *p2;
    if (iSAL2_Noise_SetParameter(p0, p1, (u8 *)&t)) {
        return TRUE;
    }
    return FALSE;
}

struct UnkVec_0205d214 {
    s32 x, y, z;
    UnkVec_0205d214(const UnkVec_0205d214 &o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkObj_0205d214 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual s32 v8(UnkVec_0205d214 a, UnkVec_0205d214 b);
};

struct UnkData_0205d214_iSAL2_SounderGroup_SetPosition {
    u8 pad0[0x28];
    UnkObj_0205d214 *f28;
};

struct UnkNode_0205d214_iSAL2_SounderGroup_SetPosition {
    UnkData_0205d214_iSAL2_SounderGroup_SetPosition *data;
    UnkNode_0205d214_iSAL2_SounderGroup_SetPosition *next;
};

struct UnkStruct_0205d214_iSAL2_SounderGroup_SetPosition {
    u8 pad0[0xac];
    u32 fac;
    UnkNode_0205d214_iSAL2_SounderGroup_SetPosition *head;
    UnkNode_0205d214_iSAL2_SounderGroup_SetPosition *cur;
    UnkNode_0205d214_iSAL2_SounderGroup_SetPosition *prev;
};

#define W18_ITER_T_iSAL2_SounderGroup_SetPosition UnkStruct_0205d214_iSAL2_SounderGroup_SetPosition
#define W18_NODE_T_iSAL2_SounderGroup_SetPosition UnkNode_0205d214_iSAL2_SounderGroup_SetPosition
#define W18_DATA_T_iSAL2_SounderGroup_SetPosition UnkData_0205d214_iSAL2_SounderGroup_SetPosition
/* Intrusive list with embedded iterator, used by the 0x0205b7a0-family objects
 * (head at +0xb0, cur +0xb4, prev +0xb8, count/enable at +0xac).
 * Define W18_ITER_T_iSAL2_SounderGroup_SetPosition to the owner struct type before including. */

extern "C" {

s32 iSAL2_SounderGroup_SetPosition(UnkStruct_0205d214_iSAL2_SounderGroup_SetPosition *p, UnkVec_0205d214 a, UnkVec_0205d214 b) {
    ((void (*)(UnkStruct_0205d214_iSAL2_SounderGroup_SetPosition *, UnkVec_0205d214, UnkVec_0205d214))iSAL1_PlaybackItem_SetPosition)(p, a, b);
    W18Iter_Reset((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
    while (W18Iter_Next((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p)) {
        UnkData_0205d214_iSAL2_SounderGroup_SetPosition *d = (UnkData_0205d214_iSAL2_SounderGroup_SetPosition *)W18Iter_Get((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
        if (d != NULL && d->f28 != NULL) {
            d->f28->v8(a, b);
        }
    }
    return 0;
}

}

s32 iSAL2_SounderGroup_GetPerfParams(s32 p0) {
    return (s32)((u8 *)p0 + 0xbc);
}

s32 iSAL2_SounderGroup_GetPerfType(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0xc8);
}

#define W18_ITER_T_iSAL2_SounderGroup_FindEntry UnkStruct_0205d2ec
#define W18_NODE_T_iSAL2_SounderGroup_FindEntry UnkNode_0205d2ec
#define W18_DATA_T_iSAL2_SounderGroup_FindEntry iSALGroupEntry
/* Intrusive list with embedded iterator, used by the 0x0205b7a0-family objects
 * (head at +0xb0, cur +0xb4, prev +0xb8, count/enable at +0xac).
 * Define W18_ITER_T_iSAL2_SounderGroup_FindEntry to the owner struct type before including. */

iSALGroupEntry *iSAL2_SounderGroup_FindEntry(UnkStruct_0205d2ec *p, void *key) {
    W18Iter_Reset((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
    while (W18Iter_Next((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p)) {
        iSALGroupEntry *d = (iSALGroupEntry *)W18Iter_Get((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
        if (d != NULL && d->sound == key) {
            return d;
        }
    }
    return (iSALGroupEntry *)NULL;
}

struct UnkVoice_0205d378 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void v06(u16 v);
    virtual void v07(s32 *p);
    virtual void v08(Fx32Vec *a, Fx32Vec *b);
    virtual void v09(s32 *p);
    virtual void v0a();
    virtual void v0b(s32 *a, s32 *b);
    virtual void v0c();
    virtual s32 v0d();
    virtual void v0e();
    virtual void v0f(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual s32 v17();
};

struct UnkData_0205d378_iSAL2_SounderGroup_PlayRandom {
    u8 pad0[4];
    u8 f4;
    u8 pad5[0x28 - 5];
    UnkVoice_0205d378 *f28;
};

struct UnkNode_0205d378_iSAL2_SounderGroup_PlayRandom {
    UnkData_0205d378_iSAL2_SounderGroup_PlayRandom *data;
    UnkNode_0205d378_iSAL2_SounderGroup_PlayRandom *next;
};

struct UnkStruct_0205d378_iSAL2_SounderGroup_PlayRandom {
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
    UnkNode_0205d378_iSAL2_SounderGroup_PlayRandom *head;
    UnkNode_0205d378_iSAL2_SounderGroup_PlayRandom *cur;
    UnkNode_0205d378_iSAL2_SounderGroup_PlayRandom *prev;
    s32 fbc;
    u32 fc0;
    u8 fc4;
    u8 fc5;
};

#define W18_ITER_T_iSAL2_SounderGroup_PlayRandom UnkStruct_0205d378_iSAL2_SounderGroup_PlayRandom
#define W18_NODE_T_iSAL2_SounderGroup_PlayRandom UnkNode_0205d378_iSAL2_SounderGroup_PlayRandom
#define W18_DATA_T_iSAL2_SounderGroup_PlayRandom UnkData_0205d378_iSAL2_SounderGroup_PlayRandom
/* Intrusive list with embedded iterator, used by the 0x0205b7a0-family objects
 * (head at +0xb0, cur +0xb4, prev +0xb8, count/enable at +0xac).
 * Define W18_ITER_T_iSAL2_SounderGroup_PlayRandom to the owner struct type before including. */

static inline void Apply_0205d378(UnkStruct_0205d378_iSAL2_SounderGroup_PlayRandom *o, UnkVoice_0205d378 *s) {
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
        iSAL1_PlaybackItem_SetGroup((u8 *)s, o->f30);
    }
}

s32 iSAL2_SounderGroup_PlayRandom(UnkStruct_0205d378_iSAL2_SounderGroup_PlayRandom *p) {
    if (p->fc5 < 100) {
        if ((s8)(((u32 (*)(void))AudioUtil_Rand)() * 100 / kRandMax) >= p->fc5) {
            return 0;
        }
    }
    if (p->fbc == 1) {
        BOOL all = TRUE;
        UnkData_0205d378_iSAL2_SounderGroup_PlayRandom *d;
        s32 found;
        s32 cnt;
        u32 base;
        W18Iter_Reset((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
        while (W18Iter_Next((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p)) {
            d = (UnkData_0205d378_iSAL2_SounderGroup_PlayRandom *)W18Iter_Get((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
            if (d != NULL && d->f4 == 0) {
                all = FALSE;
                break;
            }
        }
        if (all) {
            Debug_Printf(data_0210a2e4);
            W18Iter_Reset((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
            while (W18Iter_Next((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p)) {
                d = (UnkData_0205d378_iSAL2_SounderGroup_PlayRandom *)W18Iter_Get((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
                if (d != NULL) {
                    d->f4 = 0;
                }
            }
        }
        found = 0;
        d = 0;
        cnt = 5;
        base = kRandMax;
        do {
            s32 sel = FX_Mul(p->fac, ((s32 (*)(s32, s32))FX_Div)(((u32 (*)(void))AudioUtil_Rand)(), base));
            s32 i = 0;
            W18Iter_Reset((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
            while (W18Iter_Next((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p)) {
                if (i == sel) {
                    d = (UnkData_0205d378_iSAL2_SounderGroup_PlayRandom *)W18Iter_Get((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
                    if (d != NULL) {
                        if (d->f4 == 0) {
                            found = 1;
                            break;
                        }
                        if (--cnt == 0) {
                            found = 1;
                            break;
                        }
                    }
                }
                i++;
            }
        } while (found == 0);
        if (found == 1 && d->f28 != NULL) {
            d->f4 = 1;
            Apply_0205d378(p, d->f28);
            return d->f28->v0d();
        }
    } else if (p->fbc == 0) {
        u32 sel;
        s32 i;
        if (p->fc4 == 1) {
            if (p->fac == 1) {
                sel = 0;
                Debug_Printf(data_0210a30c);
            } else {
                BOOL ok = FALSE;
                u32 base = kRandMax;
                do {
                    u32 n = p->fac;
                    u32 r = ((u32 (*)(void))AudioUtil_Rand)();
                    sel = r * n / base;
                    if (sel != p->fc0) {
                        ok = TRUE;
                    } else {
                        Debug_Printf(data_0210a334);
                    }
                } while (!ok);
            }
        } else {
            u32 n = p->fac;
            u32 r = ((u32 (*)(void))AudioUtil_Rand)();
            sel = r * n / kRandMax;
        }
        p->fc0 = sel;
        i = 0;
        W18Iter_Reset((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
        while (W18Iter_Next((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p)) {
            UnkData_0205d378_iSAL2_SounderGroup_PlayRandom *d = (UnkData_0205d378_iSAL2_SounderGroup_PlayRandom *)W18Iter_Get((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
            if (d != NULL && d->f28 != NULL && i == sel) {
                Debug_Printf(data_0210a364, sel);
                Apply_0205d378(p, d->f28);
                return d->f28->v0d();
            }
            i++;
        }
    }
    return 1;
}

#pragma thumb reset

/* Polymorphic object with 64 vtable slots; slot N = byte offset N*4. */
#define W18_V8(a) virtual s32 v##a##0(); virtual s32 v##a##1(); virtual s32 v##a##2(); virtual s32 v##a##3(); \
    virtual s32 v##a##4(); virtual s32 v##a##5(); virtual s32 v##a##6(); virtual s32 v##a##7();
#define W18_VTABLE \
    W18_V8(0) W18_V8(1) W18_V8(2) W18_V8(3) W18_V8(4) W18_V8(5) W18_V8(6) W18_V8(7)

#pragma thumb on

struct UnkObj_0205d814 {
    W18_VTABLE
};

struct UnkData_0205d814_iSAL2_SounderGroup_PlayChain {
    u8 pad0[0x28];
    UnkObj_0205d814 *f28;
};

struct UnkNode_0205d814_iSAL2_SounderGroup_PlayChain {
    UnkData_0205d814_iSAL2_SounderGroup_PlayChain *data;
    UnkNode_0205d814_iSAL2_SounderGroup_PlayChain *next;
};

struct UnkStruct_0205d814_iSAL2_SounderGroup_PlayChain {
    u8 pad0[0xac];
    u32 fac;
    UnkNode_0205d814_iSAL2_SounderGroup_PlayChain *head;
    UnkNode_0205d814_iSAL2_SounderGroup_PlayChain *cur;
    UnkNode_0205d814_iSAL2_SounderGroup_PlayChain *prev;
    UnkObj_0205d814 *fbc;
    s32 fc0;
};

#define W18_ITER_T_iSAL2_SounderGroup_PlayChain UnkStruct_0205d814_iSAL2_SounderGroup_PlayChain
#define W18_NODE_T_iSAL2_SounderGroup_PlayChain UnkNode_0205d814_iSAL2_SounderGroup_PlayChain
#define W18_DATA_T_iSAL2_SounderGroup_PlayChain UnkData_0205d814_iSAL2_SounderGroup_PlayChain
/* Intrusive list with embedded iterator, used by the 0x0205b7a0-family objects
 * (head at +0xb0, cur +0xb4, prev +0xb8, count/enable at +0xac).
 * Define W18_ITER_T_iSAL2_SounderGroup_PlayChain to the owner struct type before including. */

extern "C" {

s32 iSAL2_SounderGroup_PlayChain(UnkStruct_0205d814_iSAL2_SounderGroup_PlayChain *p) {
    p->fc0 = 0;
    W18Iter_Reset((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
    while (W18Iter_Next((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p)) {
        UnkData_0205d814_iSAL2_SounderGroup_PlayChain *d = (UnkData_0205d814_iSAL2_SounderGroup_PlayChain *)W18Iter_Get((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
        if (d != NULL && d->f28 != NULL) {
            d->f28->v16();
        }
    }
    W18Iter_Reset((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
    while (W18Iter_Next((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p)) {
        UnkData_0205d814_iSAL2_SounderGroup_PlayChain *d = (UnkData_0205d814_iSAL2_SounderGroup_PlayChain *)W18Iter_Get((UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *)p);
        if (d != NULL) {
            UnkObj_0205d814 *o = d->f28;
            p->fbc = o;
            if (o != NULL) {
                p->fc0++;
                return o->v15();
            }
        }
    }
    return 1;
}

}

#pragma thumb reset

