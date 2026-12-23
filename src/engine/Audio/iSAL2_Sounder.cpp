// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL2_Sounder.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Audio/iSAL1_AudioManager.h"
#include "engine/Audio/iSAL1_Channel.h"
#include "engine/Audio/iSAL1_PlaybackItem.h"
#include "engine/Audio/iSAL1_Streamer.h"
#include "engine/Audio/iSAL2_Noise.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/fx/fx.h"

typedef struct UnkItem_w17 UnkItem_w17;
typedef struct UnkObj_w17 UnkObj_w17;
typedef struct UnkRes_0205bb04 UnkRes_0205bb04;
typedef struct UnkStruct_0205c0f0_sub UnkStruct_0205c0f0_sub;
typedef struct UnkVec_0205bb04 UnkVec_0205bb04;

struct UnkVec_0205bb04 {
    s32 x;
    s32 y;
    s32 z;
};

struct UnkRes_0205bb04 {
    u8 pad0[0x57];
    u8 f57;
};

struct UnkStruct_0205c0f0_sub {
    u8 pad0[0x54];
    u16 f54;
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

s32 iSAL2_Sounder_ctor(u8 *p0) {
    ((s32 (*)(...))iSAL2_Noise_ctor)();
    *(u32 *)p0 = (u32)iSAL2_Sounder_vtable;
    *(u32 *)((u8 *)p0 + 0x28) = *(u32 *)((u8 *)sSounderStatics + 0x8);
    *(u32 *)((u8 *)p0 + 0xcc) = 0;
    *(u32 *)((u8 *)p0 + 0xd0) = 0;
    *(u32 *)((u8 *)p0 + 0xc8) = 0;
    *(u16 *)((u8 *)p0 + 0xac) = 0;
    *(u16 *)((u8 *)p0 + 0xaa) = 0x2710;
    *(u32 *)((u8 *)p0 + 0xbc) = 0x1000;
    *(u32 *)((u8 *)p0 + 0xb8) = -4096;
    *(u32 *)((u8 *)p0 + 0xb0) = 0x29;
    *(u32 *)((u8 *)p0 + 0xb4) = 0x2000;
    *(u32 *)((u8 *)p0 + 0xd4) = 0;
    *(u8 *)((u8 *)p0 + 0xd8) = 0;
    return (s32)p0;
}

s32 iSAL2_Sounder_dtor(s32 p0) {
    ((s32 (*)(...))iSAL2_Noise_dtorBase)();
    return (s32)p0;
}

s32 iSAL2_Sounder_deletingDtor(s32 p0) {
    ((s32 (*)(...))iSAL2_Noise_dtorBase)();
    _ZdlPv((void *)p0);
    return (s32)p0;
}

struct UnkObj_0205ba30 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a();
    virtual BOOL v1b(void *a);
};

struct UnkStruct_0205ba30_iSAL2_Sounder_AcquireChannel {
    u8 pad0[0x34];
    void *f34;
    s8 f38;
    u8 pad39[0x68 - 0x39];
    void *f68;
    u8 pad6c[0xcc - 0x6c];
    UnkObj_0205ba30 *fcc;
    u8 pad_d0[0xd4 - 0xd0];
    s32 fd4;
};

extern "C" {

s32 iSAL2_Sounder_AcquireChannel(UnkStruct_0205ba30_iSAL2_Sounder_AcquireChannel *p) {
    if (p->f68 == NULL) {
        return 1;
    }
    if (p->fcc != NULL) {
        return 1;
    }
    if (((BOOL (*)(void *, UnkObj_0205ba30 **))iSAL1_AudioManager_AcquireChannel)(p->f68, &p->fcc)) {
        return 1;
    }
    if (p->fcc == NULL) {
        return 1;
    }
    iSAL1_PlaybackItem_SetPlaybackType((s32)p->fcc, p->f38);
    if (p->fcc->v1b(p->f34)) {
        ((void (*)(void *, UnkObj_0205ba30 *))iSAL1_AudioManager_ReleaseChannel)(p->f68, p->fcc);
        return 1;
    }
    p->fd4 = 1;
    return 0;
}

}

s32 iSAL2_Sounder_AcquireStreamer(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x68);
    if (t0 == 0) {
        return 1;
    }
    if (*(u32 *)((u8 *)p0 + 0xd0) != 0) {
        return 1;
    }
    s32 t1 = iSAL1_AudioManager_AcquireStreamer((UnkObj_w17 *)t0, (UnkItem_w17 **)((u8 *)p0 + 0xd0));
    if (t1 != 0) {
        return 1;
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0xd0);
    if (t2 == 0) {
        return 1;
    }
    s32 t3 = ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t2 + 0x64))(t2, *(u32 *)((u8 *)p0 + 0x34));
    if (t3 != 0) {
        iSAL1_AudioManager_ReleaseStreamer((UnkObj_w17 *)*(u32 *)((u8 *)p0 + 0x68), (UnkItem_w17 *)*(u32 *)((u8 *)p0 + 0xd0));
        *(u32 *)((u8 *)p0 + 0xd0) = 0;
        return 1;
    }
    *(u32 *)((u8 *)p0 + 0xd4) = 2;
    return 0;
}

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

struct UnkStruct_0205bb04_iSAL2_Sounder_Play {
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
};

extern "C" {

static inline s32 IMul_0205bb04(s32 a, s32 b) {
    return a * b;
}

static inline s32 Mul_0205bb04(s32 a, s32 b) {
    return FX_Mul(a, b);
}

BOOL iSAL2_Sounder_Play(UnkStruct_0205bb04_iSAL2_Sounder_Play *o) {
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
        d = ((u32 (*)(void))AudioUtil_Rand)() * d / kRandMax;
        val = o->f6e + (d + o->fac);
    }
    if ((o->fc8 & 2) == 2) {
        vol = o->fb0 + Mul_0205bb04(((u32 (*)(void))AudioUtil_Rand)(), o->fb4 - o->fb0) / (s32)kRandMax;
    }
    if ((o->fc8 & 4) == 4) {
        pan = o->fb8 + IMul_0205bb04(((u32 (*)(void))AudioUtil_Rand)(), o->fbc - o->fb8) / (s32)kRandMax;
    }
    if (o->f34 != 0) {
        if (o->f34->f57 == 1) {
            if (o->fd0 == 0 && iSAL2_Sounder_AcquireStreamer((u8 *)o)) {
                return TRUE;
            }
        } else {
            if (o->fcc == 0 && o->fd4 == 0 && iSAL2_Sounder_AcquireChannel((UnkStruct_0205ba30_iSAL2_Sounder_AcquireChannel *)o)) {
                return TRUE;
            }
        }
    } else {
        return TRUE;
    }
    if (iSAL2_Noise_Play((u8 *)o)) {
        Debug_Printf(data_0210a1d0);
        if (o->f34->f57 == 1) {
            if (o->fcc != 0 && !o->fcc->v1c() && !((BOOL (*)(void *, UnkSnd_0205bb04 *))iSAL1_AudioManager_ReleaseChannel)(o->f68, o->fcc)) {
                o->fcc = 0;
                o->fd4 = 0;
            }
        } else {
            if (o->fd0 != 0 && !o->fd0->v1a() && !((BOOL (*)(void *, UnkSnd_0205bb04 *))iSAL1_AudioManager_ReleaseStreamer)(o->f68, o->fd0)) {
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
        iSAL1_PlaybackItem_SetGroup((u8 *)o->fd0, o->f30);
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
        iSAL1_Streamer_SetLoop((s32)o->fd0, o->fa8);
        if (o->fd0->v0d()) {
            return TRUE;
        }
    } else {
        t2 = vol;
        o->fcc->v07(&t2);
        o->fcc->v06(val);
        iSAL1_PlaybackItem_SetGroup((u8 *)o->fcc, o->f30);
        switch (iSAL1_Channel_GetPlaybackType((s32)o->fcc)) {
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

/* Polymorphic object with 64 vtable slots; slot N = byte offset N*4. */
#define W18_V8(a) virtual s32 v##a##0(); virtual s32 v##a##1(); virtual s32 v##a##2(); virtual s32 v##a##3(); \
    virtual s32 v##a##4(); virtual s32 v##a##5(); virtual s32 v##a##6(); virtual s32 v##a##7();
#define W18_VTABLE \
    W18_V8(0) W18_V8(1) W18_V8(2) W18_V8(3) W18_V8(4) W18_V8(5) W18_V8(6) W18_V8(7)

#pragma thumb on

struct UnkObj_0205bddc {
    W18_VTABLE
};

struct UnkStruct_0205bddc_iSAL2_Sounder_Stop {
    u8 pad0[0x68];
    void *f68;
    u8 pad6c[0xcc - 0x6c];
    UnkObj_0205bddc *fcc;
    UnkObj_0205bddc *fd0;
    s32 fd4;
    u8 fd8;
};

extern "C" {

static inline s32 Release_0205bddc(UnkStruct_0205bddc_iSAL2_Sounder_Stop *p) {
    s32 e;
    if (p->fd0 == NULL) {
        return 1;
    }
    e = p->fd0->v32();
    if (e != 0) {
        if (e == 0x16) {
            return 0x16;
        }
        return 1;
    }
    e = ((s32 (*)(void *, UnkObj_0205bddc *))iSAL1_AudioManager_ReleaseStreamer)(p->f68, p->fd0);
    if (e != 0) {
        if (e == 0x14) {
            return 0x13;
        }
        return 1;
    }
    p->fd0 = 0;
    p->fd4 = 0;
    return 0;
}

s32 iSAL2_Sounder_Stop(UnkStruct_0205bddc_iSAL2_Sounder_Stop *p) {
    if (iSAL2_Noise_Stop((u8 *)p)) {
        return 1;
    }
    if (p->fd4 == 1) {
        if (p->fcc != NULL) {
            if (p->fcc->v16()) {
                return 1;
            }
            if (p->fcc != NULL && !p->fcc->v34()) {
                if (!((s32 (*)(void *, UnkObj_0205bddc *))iSAL1_AudioManager_ReleaseChannel)(p->f68, p->fcc)) {
                    p->fcc = 0;
                    p->fd4 = 0;
                }
            }
        }
    } else if (p->fd4 == 2) {
        if (p->fd0 != NULL) {
            s32 r;
            if (p->fd0->v16()) {
                return 1;
            }
            r = Release_0205bddc(p);
            if (r != 0) {
                if (r == 0x16 || r == 0x13) {
                    p->fd8 = 1;
                    return 0;
                }
                return 1;
            }
        }
    }
    return 0;
}

}

s32 iSAL2_Sounder_Pause(s32 p0) {
    s32 t0 = ((s32 (*)(...))iSAL2_Noise_Pause)();
    if (t0 != 0) {
        return 1;
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0xcc);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x3c))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x3c));
        return 0;
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0xd0);
    if (t2 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t2 + 0x3c))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x3c));
        return 0;
    }
    return 1;
}

s32 iSAL2_Sounder_Resume(s32 p0) {
    s32 t0 = ((s32 (*)(...))iSAL2_Noise_Resume)();
    if (t0 != 0) {
        return 1;
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0xcc);
    if (t1 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x40))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x40));
        return 0;
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0xd0);
    if (t2 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t2 + 0x40))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x40));
        return 0;
    }
    return 1;
}

#pragma thumb reset

/* Polymorphic object with 64 vtable slots; slot N = byte offset N*4. */

#pragma thumb on

struct UnkObj_0205bf3c {
    W18_VTABLE
};

struct UnkStruct_0205bf3c {
    W18_VTABLE
    u8 pad4[0x68 - 4];
    void *f68;
    u8 pad6c[0x7c - 0x6c];
    s32 f7c;
    u8 pad80[0xcc - 0x80];
    UnkObj_0205bf3c *fcc;
    UnkObj_0205bf3c *fd0;
    s32 fd4;
    u8 fd8;
};

extern "C" {

static inline s32 Release_0205bf3c(UnkStruct_0205bf3c *p) {
    s32 e;
    if (p->fd0 == NULL) {
        return 1;
    }
    e = p->fd0->v32();
    if (e != 0) {
        if (e == 0x16) {
            return 0x16;
        }
        return 1;
    }
    e = ((s32 (*)(void *, UnkObj_0205bf3c *))iSAL1_AudioManager_ReleaseStreamer)(p->f68, p->fd0);
    if (e != 0) {
        if (e == 0x14) {
            return 0x13;
        }
        return 1;
    }
    p->fd0 = 0;
    p->fd4 = 0;
    return 0;
}

s32 iSAL2_Sounder_Update(UnkStruct_0205bf3c *p) {
    if (p->fcc != NULL || p->fd0 != NULL) {
        ((void (*)(UnkStruct_0205bf3c *))iSAL2_Noise_Update)(p);
    }
    if (p->fcc != NULL && p->f7c == 1) {
        switch (iSAL1_Channel_GetState((u8 *)p->fcc)) {
        case 0:
        case 1:
        case 2:
            if (p->v16()) {
                return 1;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        }
    }
    if (p->fd0 != NULL) {
        if (p->fd8 == 1) {
            if (Release_0205bf3c(p) == 0) {
                Debug_Printf(data_0210a1f4);
                p->fd8 = 0;
            }
        } else if (p->f7c == 1) {
            switch (iSAL1_Streamer_GetState((u8 *)p->fd0)) {
            case 0:
            case 1:
            case 2:
                if (p->v16()) {
                    return 1;
                }
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
                break;
            }
        }
    }
    return 0;
}

}

s32 iSAL2_Sounder_OnTimer(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x34))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x34));
    return 0;
}

s32 iSAL2_Sounder_SetVolume(s32 p0, s32 p1) {
    ((s32 (*)(...))iSAL1_PlaybackItem_SetVolume)();
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd0);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x18))(t0, p1);
        if (t1 != 0) {
            return 1;
        }
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0xcc);
    if (t2 != 0) {
        s32 t3 = ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t2 + 0x18))(t2, p1);
        if (t3 != 0) {
            return 1;
        }
    }
    return 0;
}

struct UnkVal_0205c098 {
    s32 v;
    UnkVal_0205c098(const UnkVal_0205c098 &o) : v(o.v) {}
};

struct UnkObj_0205c098 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual BOOL v7(UnkVal_0205c098 a);
};

struct UnkStruct_0205c098_iSAL2_Sounder_SetFreqOffset {
    u8 pad0[0xcc];
    UnkObj_0205c098 *fcc;
    UnkObj_0205c098 *fd0;
};

extern "C" {

BOOL iSAL2_Sounder_SetFreqOffset(UnkStruct_0205c098_iSAL2_Sounder_SetFreqOffset *p, UnkVal_0205c098 h) {
    ((void (*)(UnkStruct_0205c098_iSAL2_Sounder_SetFreqOffset *, UnkVal_0205c098))iSAL1_PlaybackItem_SetFreqOffset)(p, h);
    if (p->fd0 != NULL) {
        if (p->fd0->v7(h)) {
            return TRUE;
        }
    }
    if (p->fcc != NULL) {
        if (p->fcc->v7(h)) {
            return TRUE;
        }
    }
    return FALSE;
}

}

struct UnkVal_0205c0f0 {
    s32 v;
    UnkVal_0205c0f0(const UnkVal_0205c0f0 &o) : v(o.v) {}
};

struct UnkObj_0205c0f0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual BOOL v9(UnkVal_0205c0f0 a);
};

struct UnkStruct_0205c0f0_iSAL2_Sounder_SetPan {
    u8 pad0[0x34];
    UnkStruct_0205c0f0_sub *f34;
    u8 pad38[0xcc - 0x38];
    UnkObj_0205c0f0 *fcc;
    UnkObj_0205c0f0 *fd0;
};

extern "C" {

BOOL iSAL2_Sounder_SetPan(UnkStruct_0205c0f0_iSAL2_Sounder_SetPan *p, UnkVal_0205c0f0 h) {
    ((void (*)(UnkStruct_0205c0f0_iSAL2_Sounder_SetPan *, UnkVal_0205c0f0))iSAL1_PlaybackItem_SetPan)(p, h);
    if (p->fcc != NULL) {
        if (p->f34->f54 > 1) {
            return TRUE;
        }
        switch (iSAL1_Channel_GetPlaybackType((s32)p->fcc)) {
        case 0:
        case 2: {
            return p->fcc->v9(h);
        }
        case 1:
        case 3:
            return TRUE;
        }
    } else if (p->fd0 != NULL) {
        switch (iSAL1_PlaybackItem_GetPlaybackType((s32)p->fd0)) {
        case 0:
        case 2: {
            return p->fd0->v9(h);
        }
        case 1:
        case 3:
            return TRUE;
        }
    }
    return FALSE;
}

}

struct UnkVec_0205c198 {
    s32 x, y, z;
    UnkVec_0205c198(const UnkVec_0205c198 &o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkObj_0205c198 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual s32 v8(UnkVec_0205c198 a, UnkVec_0205c198 b);
};

struct UnkStruct_0205c198_iSAL2_Sounder_SetPosition {
    u8 pad0[0xcc];
    UnkObj_0205c198 *fcc;
    UnkObj_0205c198 *fd0;
};

extern "C" {

s32 iSAL2_Sounder_SetPosition(UnkStruct_0205c198_iSAL2_Sounder_SetPosition *p, UnkVec_0205c198 a, UnkVec_0205c198 b) {
    ((void (*)(UnkStruct_0205c198_iSAL2_Sounder_SetPosition *, UnkVec_0205c198, UnkVec_0205c198))iSAL1_PlaybackItem_SetPosition)(p, a, b);
    if (p->fcc != NULL) {
        switch (iSAL1_Channel_GetPlaybackType((s32)p->fcc)) {
        case 0:
        case 2:
        case 3:
            return 1;
        case 1:
            return p->fcc->v8(a, b);
        }
    } else if (p->fd0 != NULL) {
        switch (iSAL1_PlaybackItem_GetPlaybackType((s32)p->fd0)) {
        case 0:
        case 2:
        case 3:
            return 1;
        case 1:
            return p->fd0->v8(a, b);
        }
    }
    return 0;
}

}

s32 iSAL2_Sounder_SetType(s32 p0, s32 p1) {
    ((s32 (*)(...))iSAL1_PlaybackItem_SetPlaybackType)();
    s32 t0 = *(u32 *)((u8 *)p0 + 0xcc);
    if (t0 != 0) {
        s32 t1 = iSAL1_Channel_GetPlaybackType(t0);
        if ((s32)p1 != t1) {
            return 1;
        }
    }
    return 0;
}

struct UnkObj_0205c298 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16();
    virtual BOOL v17(u8 b);
};

struct UnkStruct_0205c298_iSAL2_Sounder_SetLoop {
    u8 pad0[0xa8];
    u8 fa8;
    u8 pad_a9[0xcc - 0xa9];
    UnkObj_0205c298 *fcc;
    void *fd0;
    s32 fd4;
};

extern "C" {

BOOL iSAL2_Sounder_SetLoop(UnkStruct_0205c298_iSAL2_Sounder_SetLoop *p, u8 b) {
    iSAL2_Noise_SetLoop((s32)p, b);
    if (p->fd4 == 1) {
        if (p->fcc != NULL) {
            switch (iSAL1_Channel_GetState((u8 *)p->fcc)) {
            case 0:
            case 1:
            case 2:
                p->fa8 = b;
                if (p->fcc->v17(b)) {
                    return TRUE;
                }
                break;
            case 4:
            case 6:
                return TRUE;
            case 3:
            case 5:
                break;
            }
        }
    } else if (p->fd4 == 2) {
        if (p->fd0 != NULL) {
            switch (((u32 (*)(void *))iSAL1_Streamer_GetState)(p->fd0)) {
            case 0:
            case 1:
            case 2:
            case 10:
                ((void (*)(void *, u8))iSAL1_Streamer_SetLoop)(p->fd0, b);
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                break;
            }
        }
    }
    return FALSE;
}

}

s32 iSAL2_Sounder_SetRandomVolume(u8 *o, u16 a, u16 b) {
    *(u16 *)(o + 0xac) = b;
    *(u16 *)(o + 0xaa) = a;
    return 0;
}

s32 iSAL2_Sounder_SetRandomFreq(s32 p0, u8 *p1, u8 *p2) {
    *(u32 *)((u8 *)p0 + 0xb4) = *(u32 *)p2;
    *(u32 *)((u8 *)p0 + 0xb0) = *(u32 *)p1;
    return 0;
}

s32 iSAL2_Sounder_SetRandomPan(s32 p0, u8 *p1, u8 *p2) {
    *(u32 *)((u8 *)p0 + 0xb8) = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0xbc) = *(u32 *)p2;
    return 0;
}

s32 iSAL2_Sounder_SetRandomDelay(s32 p0, u8 *p1, u8 *p2) {
    *(u32 *)((u8 *)p0 + 0xc0) = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0xc4) = *(u32 *)p2;
    return 0;
}

s32 iSAL2_Sounder_SetRandomFlags(s32 p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0xc8) = p1;
    return 0;
}

BOOL iSAL2_Sounder_IsPlaying(iSAL2_Sounder *p) {
    if (p->voiceKind == 0) {
        return FALSE;
    }
    if (p->state == 1) {
        if (p->isTimerEnabled == 1) {
            return TRUE;
        }
        if (p->voiceKind == 1) {
            if (p->channel == NULL) {
                return FALSE;
            }
            switch (iSAL1_Channel_GetState((u8 *)p->channel)) {
            case 0:
            case 1:
            case 2:
                return FALSE;
            case 4:
            case 6:
                return TRUE;
            case 3:
            case 5:
                break;
            }
        } else if (p->voiceKind == 2) {
            if (p->streamer == NULL) {
                return FALSE;
            }
            switch (iSAL1_Streamer_GetState((u8 *)p->streamer)) {
            case 0:
            case 1:
            case 2:
            case 10:
                return FALSE;
            case 3:
            case 4:
            case 6:
            case 7:
            case 8:
            case 9:
                return TRUE;
            case 5:
                break;
            }
        }
    }
    return TRUE;
}

#pragma thumb reset

