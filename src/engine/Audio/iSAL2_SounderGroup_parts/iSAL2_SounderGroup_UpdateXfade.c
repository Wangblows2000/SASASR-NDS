// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL2_SounderGroup.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Audio/iSAL1_PlaybackItem.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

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

#pragma thumb on

struct UnkCfg_0205db00 {
    u8 pad0[0xc];
    s32 fc;
    u8 pad10[0x14];
    s32 f24;
    s32 f28;
    s32 f2c;
};

struct UnkEnt_0205db00 {
    s32 key[4];
    s32 val[4];
    s32 f20;
    u8 f24;
    u8 pad25[3];
    W87Voice *f28;
};

struct UnkNode_0205db00 {
    UnkEnt_0205db00 *data;
    UnkNode_0205db00 *next;
};

struct UnkStruct_0205db00 {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[4];
    s8 f38;
    u8 pad39[3];
    s32 f3c;
    W87Vec f40;
    W87Vec f4c;
    s32 f58;
    s32 f5c;
    s32 f60;
    u8 pad64[0xa];
    u16 f6e;
    u8 pad70[0x18];
    s32 f88[8];
    u8 pada8[4];
    s32 fac;
    UnkNode_0205db00 *head;
    UnkNode_0205db00 *cur;
    UnkNode_0205db00 *prev;
    u8 padbc[8];
    u32 fc4;
};

#define W18_ITER_T UnkStruct_0205db00
#define W18_NODE_T UnkNode_0205db00
#define W18_DATA_T UnkEnt_0205db00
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

static inline BOOL InRange_0205db00(const UnkEnt_0205db00 *e, s32 v) {
    if (v >= e->key[0] && v <= e->key[3]) {
        return TRUE;
    }
    return FALSE;
}

static inline s32 Interp_0205db00(UnkEnt_0205db00 *e, s32 v) {
    u32 j;
    s32 range;
    s32 base;
    s32 dv;
    s32 off;
    s32 t;
    if (v < e->key[0]) {
        return e->val[0];
    }
    if (v > e->key[3]) {
        return e->val[3];
    }
    for (j = 0; j < 3; j++) {
        if (v >= e->key[j] && v < e->key[j + 1]) {
            base = e->val[j];
            dv = e->val[j + 1] - e->val[j];
            range = e->key[j + 1] - e->key[j];
            off = v - e->key[j];
            t = 0;
            if (off > (*(UnkCfg_0205db00 *)sSounderGroupStatics).f28) {
                t = ((s32 (*)(s32, s32))FX_Div)(range, off);
            }
            if (t > (*(UnkCfg_0205db00 *)sSounderGroupStatics).f24) {
                base += ((s32 (*)(s32, s32))FX_Div)(dv, t);
            }
            return base;
        }
    }
    return 0;
}

static inline s32 Scale_0205db00(UnkEnt_0205db00 *e, s32 v) {
    s32 sc = 0x1000;
    if (e->f24 == 1 && e->f24 != 0 && (*(UnkCfg_0205db00 *)sSounderGroupStatics).f2c != e->f20) {
        sc = ((s32 (*)(s32, s32))FX_Div)(v, e->f20);
    }
    return sc;
}

s32 iSAL2_SounderGroup_UpdateXfade(UnkStruct_0205db00 *p, u8 force) {
    u32 idx = p->fc4;
    s32 v;
    if (idx >= 8) {
        return 0;
    }
    v = p->f88[idx];
    W18Iter_Reset(p);
    while (W18Iter_Next(p)) {
        UnkEnt_0205db00 *e = W18Iter_Get(p);
        if (e == NULL) {
            continue;
        }
        if (e->f28 != NULL && force == TRUE) {
            e->f28->v0e();
        }
        if (InRange_0205db00(e, v) == TRUE) {
            /* key, level and scale are only written through a cast: each keeps a dead stack slot */
            s32 key;
            s32 level;
            s32 vol;
            s32 scale;
            s32 out;
            s32 pitch;
            BOOL started;
            if (e->f28 == NULL) {
                continue;
            }
            *(s32 *)&key = v;
            *(s32 *)&level = Interp_0205db00(e, key);
            pitch = 0x2710;
            if ((*(UnkCfg_0205db00 *)sSounderGroupStatics).fc != level) {
                vol = level;
                pitch = AudioUtil_VolumeToAttenuation(&vol);
            }
            pitch += p->f6e;
            if (pitch > 0x2710) {
                pitch = 0x2710;
            }
            *(s32 *)&scale = Scale_0205db00(e, v);
            started = FALSE;
            if (force != FALSE) {
                started = TRUE;
            } else if (e->f28->v17() == 0) {
                started = TRUE;
            }
            if (started == TRUE) {
                W87Apply(p, e->f28);
            }
            out = FX_Mul(scale, p->f3c);
            e->f28->v07(&out);
            e->f28->v06(pitch);
            if (started == TRUE) {
                e->f28->v0d();
            }
        } else {
            if (e->f28 != NULL && e->f28->v17() == 1) {
                e->f28->v0e();
            }
        }
    }
    return 0;
}

}

#pragma thumb reset
