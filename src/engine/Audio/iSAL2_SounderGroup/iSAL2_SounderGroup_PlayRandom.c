// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkVec_0205d378 { s32 x, y, z; };

struct UnkVoice_0205d378 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void v06(u16 v);
    virtual void v07(s32 *p);
    virtual void v08(UnkVec_0205d378 *a, UnkVec_0205d378 *b);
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

struct UnkData_0205d378 {
    u8 pad0[4];
    u8 f4;
    u8 pad5[0x28 - 5];
    UnkVoice_0205d378 *f28;
};

struct UnkNode_0205d378 {
    UnkData_0205d378 *data;
    UnkNode_0205d378 *next;
};

struct UnkStruct_0205d378 {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[4];
    s8 f38;
    u8 pad39[7];
    UnkVec_0205d378 f40;
    UnkVec_0205d378 f4c;
    s32 f58;
    s32 f5c;
    s32 f60;
    u8 pad64[0xa];
    u16 f6e;
    u8 pad70[0x3c];
    u32 fac;
    UnkNode_0205d378 *head;
    UnkNode_0205d378 *cur;
    UnkNode_0205d378 *prev;
    s32 fbc;
    u32 fc0;
    u8 fc4;
    u8 fc5;
};

#define W18_ITER_T UnkStruct_0205d378
#define W18_NODE_T UnkNode_0205d378
#define W18_DATA_T UnkData_0205d378
#include <w18/iterlist.h>

extern "C" {
extern u32 kRandMax;
extern char data_0210a2e4[];
extern char data_0210a30c[];
extern char data_0210a334[];
extern char data_0210a364[];
u32 AudioUtil_Rand(void);
s32 FX_Div(s32 a, s32 b);
s32 FX_Mul(s32 a, s32 b);
void Debug_Printf(const char *fmt, ...);
s32 iSAL1_PlaybackItem_GetPlaybackType(UnkVoice_0205d378 *v);
void iSAL1_PlaybackItem_SetPlaybackType(UnkVoice_0205d378 *v, s32 mode);
void iSAL1_PlaybackItem_SetGroup(UnkVoice_0205d378 *v, s32 x);
s32 iSAL2_SounderGroup_PlayRandom(UnkStruct_0205d378 *p);
}

static inline void Apply_0205d378(UnkStruct_0205d378 *o, UnkVoice_0205d378 *s) {
    if (s != NULL) {
        if (o->f38 != iSAL1_PlaybackItem_GetPlaybackType(s)) {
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
            UnkVec_0205d378 b;
            UnkVec_0205d378 a;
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

s32 iSAL2_SounderGroup_PlayRandom(UnkStruct_0205d378 *p) {
    if (p->fc5 < 100) {
        if ((s8)(AudioUtil_Rand() * 100 / kRandMax) >= p->fc5) {
            return 0;
        }
    }
    if (p->fbc == 1) {
        BOOL all = TRUE;
        UnkData_0205d378 *d;
        s32 found;
        s32 cnt;
        u32 base;
        W18Iter_Reset(p);
        while (W18Iter_Next(p)) {
            d = W18Iter_Get(p);
            if (d != NULL && d->f4 == 0) {
                all = FALSE;
                break;
            }
        }
        if (all) {
            Debug_Printf(data_0210a2e4);
            W18Iter_Reset(p);
            while (W18Iter_Next(p)) {
                d = W18Iter_Get(p);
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
            s32 sel = FX_Mul(p->fac, FX_Div(AudioUtil_Rand(), base));
            s32 i = 0;
            W18Iter_Reset(p);
            while (W18Iter_Next(p)) {
                if (i == sel) {
                    d = W18Iter_Get(p);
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
                    u32 r = AudioUtil_Rand();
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
            u32 r = AudioUtil_Rand();
            sel = r * n / kRandMax;
        }
        p->fc0 = sel;
        i = 0;
        W18Iter_Reset(p);
        while (W18Iter_Next(p)) {
            UnkData_0205d378 *d = W18Iter_Get(p);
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
