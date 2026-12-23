// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL1_Streamer_DS.h"
#include "engine/Audio/AudioFile.h"
#include "engine/Audio/iSAL1_Streamer.h"
#include "engine/Audio/types.h"
#include "game/Racer/Racer.h"
#include "libs/MSL/common/printf.h"
#include "libs/NitroSystem/snd/snd_heap.h"
#include "libs/NitroSystem/snd/sndarc.h"
#include "libs/NitroSystem/snd/sndarc_player.h"
#include "libs/NitroSystem/snd/sndarc_stream.h"

typedef struct UnkStruct_0205a8c0_sub UnkStruct_0205a8c0_sub;
typedef struct UnkStruct_0205a920_sub UnkStruct_0205a920_sub;
typedef struct UnkStruct_0205a998_sub UnkStruct_0205a998_sub;
typedef struct UnkVal_0205a8c0 UnkVal_0205a8c0;
typedef struct UnkVal_0205a998 UnkVal_0205a998;

struct UnkVal_0205a8c0 { s32 v; };

struct UnkStruct_0205a8c0_sub {
    u8 pad0[0x48];
    u32 f48;
    u8 pad4c[0x54 - 0x4c];
    u16 f54;
};

struct UnkVal_0205a998 { s32 v; };

struct UnkStruct_0205a998_sub {
    u8 pad0[0x48];
    u32 f48;
    u8 pad4c[0x54 - 0x4c];
    u16 f54;
};

struct UnkStruct_0205a920_sub {
    u8 pad0[0x48];
    u32 f48;
    u8 pad4c[0x54 - 0x4c];
    u16 f54;
};

extern "C" void _ZdlPv(void *p);

/* Polymorphic object with 64 vtable slots; slot N = byte offset N*4. */
#define W18_V8(a) virtual s32 v##a##0(); virtual s32 v##a##1(); virtual s32 v##a##2(); virtual s32 v##a##3(); \
    virtual s32 v##a##4(); virtual s32 v##a##5(); virtual s32 v##a##6(); virtual s32 v##a##7();
#define W18_VTABLE \
    W18_V8(0) W18_V8(1) W18_V8(2) W18_V8(3) W18_V8(4) W18_V8(5) W18_V8(6) W18_V8(7)

#pragma thumb on

/* slot index: octal-ish name vAB = slot A*8+B */
struct UnkStruct_0205a5c0 {
    W18_VTABLE
    u8 pad4[0x94 - 4];
    u8 f94[0x164 - 0x94];
    u8 f164;
};

extern "C" {

UnkStruct_0205a5c0 *iSAL1_Streamer_DS_ctor(UnkStruct_0205a5c0 *p, u32 a, u32 b, u8 c) {
    ((void (*)(UnkStruct_0205a5c0 *, u32, u32))iSAL1_Streamer_ctor)(p, a, b);
    *(void **)p = iSAL1_Streamer_DS_vtable;
    AudioFile_ctor(p->f94);
    p->v26();
    p->f164 = c;
    return p;
}

}

s32 iSAL1_Streamer_DS_dtor(s32 p0) {
    AudioFile_dtor(((u8 *)p0 + 0x94));
    iSAL1_Streamer_dtorBase(p0);
    return (s32)p0;
}

s32 iSAL1_Streamer_DS_deletingDtor(s32 p0) {
    AudioFile_dtor(((u8 *)p0 + 0x94));
    iSAL1_Streamer_dtorBase(p0);
    _ZdlPv((void *)p0);
    return (s32)p0;
}

void iSAL1_Streamer_DS_Reset(iSAL1_Streamer_DS *p) {
    u32 i;
    iSAL1_Streamer_Reset((u8 *)p);
    for (i = 0; i < 2; i++) {
        ((u32 *)&p->channels)[i] = 0;
    }
    p->unk_148 = 0;
    p->unk_14c = 0;
    p->unk_154 = 0;
    p->unk_151 = 0;
    p->unk_152 = 0;
    p->unk_150 = 0;
    p->unk_15c = 0;
    p->unk_158 = 0;
    p->unk_160 = 0;
    p->isPaused = 0;
    p->pausePosition = 0;
}

s32 iSAL1_Streamer_DS_Acquire(void) {
    s32 t0 = ((s32 (*)(...))iSAL1_Streamer_Acquire)();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

s32 iSAL1_Streamer_DS_Release(void) {
    s32 t0 = ((s32 (*)(...))iSAL1_Streamer_Release)();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

s32 iSAL1_Streamer_DS_Open(UnkStruct_0205a6a0 *p, UnkStruct_0205a6a0_sub *s) {
    char buf[0x100];
    p->f34 = s;
    p->f8168 = (void *)NNS_SndHeapCreate((s32)p->f165, 0x8000);
    sprintf(buf, data_02109de8, p->f34->f50);
    NNS_SndArcInit((W44StrmFile_NNS_SndArcInit *)p->f816c, buf, (u32)p->f8168, 0);
    NNS_SndArcPlayerSetup(p->f8168);
    NNS_SndArcStrmInit(0xf, (s32)p->f8168);
    NNS_SndStrmHandleInit(p->f820c);
    p->f7c = 8;
    return 0;
}

s32 iSAL1_Streamer_DS_Close(u8 *p0) {
    s32 t0 = ((s32 (*)(...))iSAL1_Streamer_Close)();
    if (t0 != 0) {
        return 1;
    }
    NNS_SndStrmHandleRelease(((u8 *)p0 + 0x820c));
    NNS_SndHeapDestroy((u8 *)*(u32 *)((u8 *)p0 + 0x8168));
    *(u32 *)((u8 *)p0 + 0x8168) = 0;
    *(u32 *)((u8 *)p0 + 0x7c) = 1;
    return 0;
}

s32 iSAL1_Streamer_DS_Play(u8 *p0) {
    s32 t0 = iSAL1_Streamer_Play();
    if (t0 != 0) {
        return 1;
    }
    ((s32 (*)(...))NNS_SndArcStrmStart)(((u8 *)p0 + 0x820c), 0, 0);
    *(u32 *)((u8 *)p0 + 0x7c) = 4;
    return 0;
}

s32 iSAL1_Streamer_DS_Stop(u8 *p0) {
    s32 t0 = iSAL1_Streamer_Stop();
    if (t0 != 0) {
        return 1;
    }
    NNS_SndArcStrmStop((void **)((u8 *)p0 + 0x820c), 0);
    *(u32 *)((u8 *)p0 + 0x7c) = 2;
    *(u32 *)((u8 *)p0 + 0x8210) = 0;
    return 0;
}

s32 iSAL1_Streamer_DS_Pause(iSAL1_Streamer_DS *p) {
    if (((BOOL (*)(iSAL1_Streamer_DS *))iSAL1_Streamer_Pause)(p)) {
        return 1;
    }
    p->pausePosition = NNS_SndArcStrmGetCurrentPlayingPos((u8 **)((u8 *)&p->streamHandle));
    NNS_SndArcStrmStop((void **)((u8 *)&p->streamHandle), 0);
    p->isPaused = 1;
    return 0;
}

s32 iSAL1_Streamer_DS_Resume(s32 p0) {
    s32 t0 = iSAL1_Streamer_Resume();
    if (t0 != 0) {
        return 1;
    }
    if (*(u32 *)((u8 *)p0 + 0x8210) == 1) {
        ((s32 (*)(...))NNS_SndArcStrmStart)(((u8 *)p0 + 0x820c), 0, *(u32 *)((u8 *)p0 + 0x821c));
        *(u32 *)((u8 *)p0 + 0x8210) = 0;
    }
    return 0;
}

s32 iSAL1_Streamer_DS_Update(UnkStruct_0205a7f0 *p) {
    u32 r;
    ((void (*)(UnkStruct_0205a7f0 *))iSAL1_Streamer_Update)(p);
    if (p->f34 == NULL) {
        return 0;
    }
    if (p->f34->f48 == 0) {
        return 1;
    }
    NNS_SndArcStrmGetTimeLength((u8 **)p->f820c);
    r = NNS_SndArcStrmGetCurrentPlayingPos((u8 **)p->f820c);
    if (p->f7c == 4 && p->f8210 == 0 && r == 0) {
        if (p->f88) {
            ((void (*)(void *, u32, u32))NNS_SndArcStrmStart)(p->f820c, 0, 0);
        } else {
            p->f7c = 2;
            Debug_Printf((const char *)data_02109df4);
        }
    }
    return 0;
}

s32 iSAL1_Streamer_DS_ApplyVolume(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x34);
    if (t0 == 0) {
        return 1;
    }
    if (*(u32 *)((u8 *)t0 + 0x48) == 0) {
        return 1;
    }
    if (*(u16 *)(t0 + 0x54) == 0) {
        return 1;
    }
    if (*(u32 *)((u8 *)p0 + 0x7c) == 4) {
        s32 t1 = *(u16 *)((u8 *)p0 + 0x6e);
        s32 v2;
        if ((u32)t1 > (u32)0xbb8) {
            v2 = 0;
        } else {
            s32 t3 = _s32_div_f(t1, 0x18);
            v2 = (0x7f - t3);
        }
        NNS_SndArcStrmSetChannelVolume((void **)((u8 *)p0 + 0x820c), 0, v2);
        NNS_SndArcStrmSetChannelVolume((void **)((u8 *)p0 + 0x820c), 1, v2);
    }
    return 0;
}

struct UnkObj_0205a8c0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(UnkVal_0205a8c0 *a);
};

struct UnkStruct_0205a8c0_iSAL1_Streamer_DS_ApplyFreq {
    u8 pad0[0x34];
    UnkStruct_0205a8c0_sub *f34;
    u8 pad38[0x3c - 0x38];
    UnkVal_0205a8c0 f3c;
    u8 pad40[0x8c - 0x40];
    UnkObj_0205a8c0 *f8c[2];
};

extern "C" s32 iSAL1_Streamer_DS_ApplyFreq(UnkStruct_0205a8c0_iSAL1_Streamer_DS_ApplyFreq *p) {
    s32 i;
    if (p->f34 == NULL) {
        return 1;
    }
    if (p->f34->f48 == 0) {
        return 1;
    }
    if (p->f34->f54 == 0) {
        return 1;
    }
    for (i = 0; i < p->f34->f54; i++) {
        if (p->f8c[i] != NULL) {
            UnkVal_0205a8c0 v = p->f3c;
            p->f8c[i]->v7(&v);
        }
    }
    return 0;
}

struct UnkObj_0205a920 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(Fx32Vec *a, Fx32Vec *b);
};

struct UnkStruct_0205a920_iSAL1_Streamer_DS_ApplyPosition {
    u8 pad0[0x34];
    UnkStruct_0205a920_sub *f34;
    u8 pad38[0x40 - 0x38];
    Fx32Vec f40;
    Fx32Vec f4c;
    u8 pad58[0x8c - 0x58];
    UnkObj_0205a920 *f8c[2];
};

extern "C" s32 iSAL1_Streamer_DS_ApplyPosition(UnkStruct_0205a920_iSAL1_Streamer_DS_ApplyPosition *p) {
    s32 i;
    if (p->f34 == NULL) {
        return 1;
    }
    if (p->f34->f48 == 0) {
        return 1;
    }
    if (p->f34->f54 == 0) {
        return 1;
    }
    for (i = 0; i < p->f34->f54; i++) {
        if (p->f8c[i] != NULL) {
            Fx32Vec a;
            Fx32Vec b;
            b = p->f4c;
            a = p->f40;
            p->f8c[i]->v8(&a, &b);
        }
    }
    return 0;
}

struct UnkObj_0205a998 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void v9(UnkVal_0205a998 *a);
};

struct UnkStruct_0205a998_iSAL1_Streamer_DS_ApplyPan {
    u8 pad0[0x34];
    UnkStruct_0205a998_sub *f34;
    u8 pad38[0x60 - 0x38];
    s32 f60;
    u8 pad64[0x8c - 0x64];
    UnkObj_0205a998 *f8c[2];
};

extern "C" s32 iSAL1_Streamer_DS_ApplyPan(UnkStruct_0205a998_iSAL1_Streamer_DS_ApplyPan *p) {
    s32 i;
    if (p->f34 == NULL) {
        return 1;
    }
    if (p->f34->f48 == 0) {
        return 1;
    }
    if (p->f34->f54 == 0) {
        return 1;
    }
    for (i = 0; i < p->f34->f54; i++) {
        if (p->f8c[i] != NULL) {
            if (i == 0) {
                if (p->f34->f54 == 1) {
                    UnkVal_0205a998 a;
                    a.v = p->f60;
                    p->f8c[i]->v9(&a);
                } else {
                    UnkVal_0205a998 b;
                    b.v = -0x1000;
                    p->f8c[i]->v9(&b);
                }
            } else {
                UnkVal_0205a998 c;
                c.v = 0x1000;
                p->f8c[i]->v9(&c);
            }
        }
    }
    return 0;
}

#pragma thumb reset

