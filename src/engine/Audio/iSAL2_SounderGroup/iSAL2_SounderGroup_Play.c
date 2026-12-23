// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w87/sndgrp.h>

#pragma thumb on

struct UnkVoice_0205c810 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c();
    virtual s32 v0d();
};

struct UnkEnt_0205c810 {
    u32 f0;
    u8 f4;
    u8 pad5[0x23];
    W87Voice *f28;
};

struct UnkNode_0205c810 {
    UnkEnt_0205c810 *data;
    UnkNode_0205c810 *next;
};

struct UnkStruct_0205c810 {
    u8 pad0[0x30];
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
    u8 pad70[0x3c];
    u32 fac;
    UnkNode_0205c810 *head;
    UnkNode_0205c810 *cur;
    UnkNode_0205c810 *prev;
    u32 fbc;
    u8 fc0;
    u8 padc1[7];
    s32 fc8;
    u8 fcc;
};

#define W18_ITER_T UnkStruct_0205c810
#define W18_NODE_T UnkNode_0205c810
#define W18_DATA_T UnkEnt_0205c810
#include <w18/iterlist.h>

static inline void Apply_0205c810(UnkStruct_0205c810 *o, W87Voice *s) {
    W87Vec a;
    W87Vec b;
    s32 d;
    s32 c;
    s32 t;
    if (s != NULL) {
        if (o->f38 != iSAL1_PlaybackItem_GetPlaybackType(s)) {
            if (s->v17() == 1) {
                s->v0e();
            }
            iSAL1_PlaybackItem_SetPlaybackType(s, o->f38);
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
        iSAL1_PlaybackItem_SetGroup(s, o->f30);
    }
}

extern "C" {

BOOL iSAL2_Noise_Play(UnkStruct_0205c810 *p);
s32 iSAL2_SounderGroup_PlayChain(UnkStruct_0205c810 *p);
s32 iSAL2_SounderGroup_PlayRandom(UnkStruct_0205c810 *p);
s32 iSAL2_SounderGroup_PlayIndex(UnkStruct_0205c810 *p);
s32 iSAL2_SounderGroup_UpdateXfade(UnkStruct_0205c810 *p, s32 a);

s32 iSAL2_SounderGroup_Play(UnkStruct_0205c810 *p) {
    p->fcc = 0;
    if (iSAL2_Noise_Play(p)) {
        return 1;
    }
    if (p->fac == 0) {
        return 1;
    }
    switch (p->fc8) {
    case 4:
        return iSAL2_SounderGroup_PlayChain(p);
    case 3:
        W18Iter_Reset(p);
        while (W18Iter_Next(p)) {
            UnkEnt_0205c810 *e = W18Iter_Get(p);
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
        return iSAL2_SounderGroup_PlayRandom(p);
    case 2: {
        u32 i;
        u32 idx;
        if (p->fbc >= p->fac) {
            p->fbc = 0;
        }
        idx = p->fbc;
        i = 0;
        W18Iter_Reset(p);
        while (W18Iter_Next(p)) {
            UnkEnt_0205c810 *e = W18Iter_Get(p);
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
        return iSAL2_SounderGroup_PlayIndex(p);
    case 0:
        return iSAL2_SounderGroup_UpdateXfade(p, 0);
    }
    return 0;
}

}

#pragma thumb reset
