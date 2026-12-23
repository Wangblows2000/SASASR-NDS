// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} UnkVec_0205bb04;

struct UnkSnd_0205bb04 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void v06(u32 v);
    virtual void v07(s32 *p);
    virtual void v08(UnkVec_0205bb04 *a, UnkVec_0205bb04 *b);
    virtual void v09(s32 *p);
    virtual void v0a(); virtual void v0b(); virtual void v0c();
    virtual BOOL v0d();
    virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(u8 v);
    virtual void v18(); virtual void v19();
    virtual BOOL v1a();
    virtual void v1b();
    virtual BOOL v1c();
};

typedef struct {
    u8 pad0[0x57];
    u8 f57;
} UnkRes_0205bb04;

typedef struct {
    u8 pad0[0x30];
    s32 f30;
    UnkRes_0205bb04 *f34;
    s8 f38;
    u8 pad39[3];
    s32 f3c;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
    s32 f54;
    u8 pad58[8];
    s32 f60;
    u8 pad64[4];
    void *f68;
    u8 pad6c[2];
    u16 f6e;
    u8 pad70[0x38];
    u8 fa8;
    u8 pad9;
    u16 faa;
    u16 fac;
    u8 padae[2];
    s32 fb0;
    s32 fb4;
    s32 fb8;
    s32 fbc;
    u8 padc0[8];
    u32 fc8;
    UnkSnd_0205bb04 *fcc;
    UnkSnd_0205bb04 *fd0;
    void *fd4;
} UnkStruct_0205bb04;

extern "C" {
extern u32 kRandMax;
extern char data_0210a1d0[];
u32 AudioUtil_Rand(void);
s32 FX_Mul(s32 a, s32 b);
BOOL iSAL2_Sounder_AcquireStreamer(UnkStruct_0205bb04 *o);
BOOL iSAL2_Sounder_AcquireChannel(UnkStruct_0205bb04 *o);
BOOL iSAL2_Noise_Play(UnkStruct_0205bb04 *o);
void Debug_Printf(const char *fmt, ...);
BOOL iSAL1_AudioManager_ReleaseChannel(void *m, UnkSnd_0205bb04 *p);
BOOL iSAL1_AudioManager_ReleaseStreamer(void *m, UnkSnd_0205bb04 *p);
void iSAL1_PlaybackItem_SetGroup(UnkSnd_0205bb04 *p, s32 v);
void iSAL1_Streamer_SetLoop(UnkSnd_0205bb04 *p, u8 v);
s32 iSAL1_Channel_GetPlaybackType(UnkSnd_0205bb04 *p);

static inline s32 IMul_0205bb04(s32 a, s32 b) {
    return a * b;
}

static inline s32 Mul_0205bb04(s32 a, s32 b) {
    return FX_Mul(a, b);
}

BOOL iSAL2_Sounder_Play(UnkStruct_0205bb04 *o) {
    UnkVec_0205bb04 b1;
    UnkVec_0205bb04 a1;
    UnkVec_0205bb04 b2;
    UnkVec_0205bb04 a2;
    s32 t1;
    s32 u1;
    s32 t2;
    s32 u2;
    u16 val;
    s32 pan;
    s32 vol;
    s32 d;

    val = o->f6e;
    pan = o->f60;
    vol = o->f3c;
    if ((o->fc8 & 1) == 1) {
        d = o->faa - o->fac;
        d = AudioUtil_Rand() * d / kRandMax;
        val = o->f6e + (d + o->fac);
    }
    if ((o->fc8 & 2) == 2) {
        vol = o->fb0 + Mul_0205bb04(AudioUtil_Rand(), o->fb4 - o->fb0) / (s32)kRandMax;
    }
    if ((o->fc8 & 4) == 4) {
        pan = o->fb8 + IMul_0205bb04(AudioUtil_Rand(), o->fbc - o->fb8) / (s32)kRandMax;
    }
    if (o->f34 != 0) {
        if (o->f34->f57 == 1) {
            if (o->fd0 == 0 && iSAL2_Sounder_AcquireStreamer(o)) {
                return TRUE;
            }
        } else {
            if (o->fcc == 0 && o->fd4 == 0 && iSAL2_Sounder_AcquireChannel(o)) {
                return TRUE;
            }
        }
    } else {
        return TRUE;
    }
    if (iSAL2_Noise_Play(o)) {
        Debug_Printf(data_0210a1d0);
        if (o->f34->f57 == 1) {
            if (o->fcc != 0 && !o->fcc->v1c() && !iSAL1_AudioManager_ReleaseChannel(o->f68, o->fcc)) {
                o->fcc = 0;
                o->fd4 = 0;
            }
        } else {
            if (o->fd0 != 0 && !o->fd0->v1a() && !iSAL1_AudioManager_ReleaseStreamer(o->f68, o->fd0)) {
                o->fd0 = 0;
                o->fd4 = 0;
            }
        }
        return TRUE;
    }
    if (o->f34->f57 == 1) {
        t1 = vol;
        o->fd0->v07(&t1);
        o->fd0->v06(val);
        iSAL1_PlaybackItem_SetGroup(o->fd0, o->f30);
        switch (o->f38) {
        case 0:
            u1 = pan;
            o->fd0->v09(&u1);
            break;
        case 1:
            a1.x = o->f4c;
            a1.y = o->f50;
            a1.z = o->f54;
            b1.x = o->f40;
            b1.y = o->f44;
            b1.z = o->f48;
            o->fd0->v08(&b1, &a1);
            break;
        }
        iSAL1_Streamer_SetLoop(o->fd0, o->fa8);
        if (o->fd0->v0d()) {
            return TRUE;
        }
    } else {
        t2 = vol;
        o->fcc->v07(&t2);
        o->fcc->v06(val);
        iSAL1_PlaybackItem_SetGroup(o->fcc, o->f30);
        switch (iSAL1_Channel_GetPlaybackType(o->fcc)) {
        case 0:
            u2 = pan;
            o->fcc->v09(&u2);
            break;
        case 1:
            a2.x = o->f4c;
            a2.y = o->f50;
            a2.z = o->f54;
            b2.x = o->f40;
            b2.y = o->f44;
            b2.z = o->f48;
            o->fcc->v08(&b2, &a2);
            break;
        }
        o->fcc->v17(o->fa8);
        if (o->fcc->v0d()) {
            return TRUE;
        }
    }
    return FALSE;
}
}

#pragma thumb reset
