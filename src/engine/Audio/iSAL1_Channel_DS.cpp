// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL1_Channel_DS.h"
#include "engine/Audio/iSAL1_AudioManager_DS.h"
#include "engine/Audio/iSAL1_Channel.h"
#include "engine/Audio/iSAL1_PlaybackItem.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/snd/snd_command.h"
#include "libs/NitroSDK/snd/snd_interface.h"
#include "libs/NitroSDK/snd/snd_util.h"

typedef struct UnkEntry_0205a388 UnkEntry_0205a388;
typedef struct UnkObj_0205895c UnkObj_0205895c;
typedef struct UnkObj_02058b10 UnkObj_02058b10;
typedef struct UnkStruct_02109c68 UnkStruct_02109c68;

struct UnkStruct_02109c68 {
    u8 pad0[8];
    u32 f8;
};

struct UnkEntry_0205a388 {
    u8 pad0[0x34];
    void *f34;
    u32 f38;
    u8 pad3c[0x1b];
    u8 f57;
    u8 pad58[2];
    s8 f5a;
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

struct UnkObj_0205a230 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15();
    virtual void v16(); /* 0x58 */
    u8 pad4[0x90];
    s8 f94;
};

extern "C" {

UnkObj_0205a230 *iSAL1_Channel_DS_ctor(UnkObj_0205a230 *o, s32 a, s32 b, s8 ch) {
    iSAL1_Channel_ctor((UnkObj_0205895c *)o, a, b);
    *(void **)o = iSAL1_Channel_DS_vtable;
    o->v16();
    o->f94 = ch;
    return o;
}
}

s32 iSAL1_Channel_DS_dtor(s32 p0) {
    ((s32 (*)(...))iSAL1_Channel_dtorBase)(p0);
    return (s32)p0;
}

s32 iSAL1_Channel_DS_deletingDtor(s32 p0) {
    ((s32 (*)(...))iSAL1_Channel_dtorBase)(p0);
    _ZdlPv((void *)p0);
    return (s32)p0;
}

void iSAL1_Channel_DS_Reset(s32 p0) {
    ((s32 (*)(...))iSAL1_Channel_Reset)(p0);
    *(u16 *)((u8 *)p0 + 0x96) = 0x40;
    *(u16 *)((u8 *)p0 + 0x98) = 0x64;
}

s32 iSAL1_Channel_DS_ApplyVolume(s32 p0) {
    s32 t0 = ((s32 (*)(...))iSAL1_Channel_ApplyVolume)(p0);
    if (t0 == 0) {
        t0 = iSAL1_Channel_DS_PS2CalcAndSetVolume((UnkStruct_0205a500 *)p0);
    }
    return t0;
}

s32 iSAL1_Channel_DS_ApplyFreq(UnkStruct_0205a2a0 *o) {
    fx32 t;
    s32 r = iSAL1_Channel_ApplyFreq((iSAL1_Channel *)o);
    if (r != 0) {
        return r;
    }
    iSAL1_PlaybackItem_GetFinalFrequency((u8 *)&t, (u8 *)o);
    o->f9c = 0xffb0ff / (FX_Mul(o->f34->f30, t) >> 12);
    if (o->f9c < 0x10) {
        o->f9c = 0x10;
    } else if (o->f9c > 0xffff) {
        o->f9c = 0xffff;
    }
    SND_SetChannelTimer(1 << o->f94, o->f9c);
    return 0;
}

s32 iSAL1_Channel_DS_ApplyPosition(s32 p0) {
    s32 t0 = ((s32 (*)(...))iSAL1_Channel_ApplyPosition)(p0);
    if (t0 == 0) {
        t0 = iSAL1_Channel_DS_PS2CalcAndSetVolume((UnkStruct_0205a500 *)p0);
    }
    return t0;
}

s32 iSAL1_Channel_DS_ApplyPan(s32 p0) {
    s32 t0 = ((s32 (*)(...))iSAL1_Channel_ApplyPan)(p0);
    if (t0 == 0) {
        t0 = iSAL1_Channel_DS_PS2CalcAndSetVolume((UnkStruct_0205a500 *)p0);
    }
    return t0;
}

s32 iSAL1_Channel_DS_unk_0205a32c(s32 p0) {
    *(u32 *)((u8 *)p0 + 0x88) = 0;
    return 0;
}

s32 iSAL1_Channel_DS_IsPlaying(u8 *p0) {
    s32 t0 = iSAL1_AudioManager_DS_GetActiveChannelMask(*(u32 *)((u8 *)p0 + 0x68));
    s32 t1 = *(s8 *)((u8 *)p0 + 0x94);
    s32 t2 = (1 << *(s8 *)((u8 *)p0 + 0x94));
    s32 v3 = 1;
    if (t2 != (t0 & (1 << *(s8 *)((u8 *)p0 + 0x94)))) {
        s32 t4 = ((s32 (*)(...))iSAL1_Channel_IsPlaying)(p0, t1, t2, v3);
        v3 = t4;
    }
    return v3;
}

s32 iSAL1_Channel_DS_AttachData(u8 *p0, u8 *p1) {
    s32 t0 = iSAL1_Channel_AttachData(p0, p1);
    s32 v1 = t0;
    if (t0 == 0) {
        *(u32 *)((u8 *)p0 + 0x7c) = 2;
        v1 = 0;
    }
    return v1;
}

s32 iSAL1_Channel_DS_DetachData(u8 *p0) {
    s32 t0 = ((s32 (*)(...))iSAL1_Channel_DetachData)(p0);
    s32 v1 = t0;
    if (t0 == 0) {
        *(u32 *)((u8 *)p0 + 0x7c) = 1;
        v1 = 0;
    }
    return v1;
}

struct UnkObj_0205a388 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10();
    virtual void v11(); /* 0x44 */
    virtual void v12(); /* 0x48 */
    u8 pad4[0x30];
    UnkEntry_0205a388 *f34;
    u8 pad38[0x4c];
    u8 f84;
    u8 pad85[0xf];
    s8 f94;
    u8 pad95;
    s16 f96;
    s16 f98;
    u8 pad9a[2];
    u32 f9c;
};

extern "C" {

s32 iSAL1_Channel_DS_Play(UnkObj_0205a388 *o) {
    UnkEntry_0205a388 *e;
    s32 fmt;
    void *data;
    s32 r = ((s32 (*)(UnkObj_0205a388 *))iSAL1_Channel_Play)(o);
    if (r != 0) {
        return r;
    }
    e = o->f34;
    fmt = 2;
    switch (e->f5a) {
    case 7:
        fmt = 0;
        break;
    case 8:
        fmt = 1;
        break;
    case 9:
        break;
    }
    data = e->f34;
    o->v12();
    o->v11();
    ((void (*)(s32, s32, void *, s32, s32, u32, u8, s32, u32, s32))SND_SetupChannelPcm)(o->f94, fmt, data, o->f84 ? 1 : 2, 1, (o->f34->f38 >> 2) - 1, o->f98, 0, o->f9c, o->f96);
    SND_FlushCommand(0);
    if (!o->f34->f57) {
        SND_StartTimer(1 << o->f94, 0, 0, 0);
    }
    return 0;
}
}

BOOL iSAL1_Channel_DS_Stop(iSAL1_Channel_DS *p) {
    BOOL r = ((BOOL (*)(iSAL1_Channel_DS *))iSAL1_Channel_Stop)(p);
    if (r != 0) {
        return r;
    }
    SND_StopTimer(1 << p->hwChannel, 0, 0, 0);
    SND_FlushCommand(0);
    return FALSE;
}

BOOL iSAL1_Channel_DS_Pause(iSAL1_Channel *p) {
    BOOL r = iSAL1_Channel_Pause(p);
    if (r != 0) {
        return r;
    }
    SND_StopTimer(1 << p->unk_94, 0, 0, 0);
    SND_FlushCommand(0);
    return FALSE;
}

s32 iSAL1_Channel_DS_Resume(s32 p0) {
    s32 t0 = ((s32 (*)(...))iSAL1_Channel_Resume)(p0);
    s32 v1 = t0;
    if (t0 == 0) {
        if (*(u8 *)((u8 *)p0 + 0x84) == 1) {
            SND_StartTimer((1 << *(s8 *)((u8 *)p0 + 0x94)), 0, 0, 0);
            SND_FlushCommand(0);
        }
        v1 = 0;
    }
    return v1;
}

struct UnkStruct_0205a4b4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual s32 v1f();
    u8 pad4[0x7c - 4];
    s32 f7c;
};

extern "C" {

s32 iSAL1_Channel_DS_Update(UnkStruct_0205a4b4 *p) {
    s32 r = iSAL1_Channel_Update((UnkObj_02058b10 *)p);
    if (r != 0) {
        return r;
    }
    r = p->v1f();
    if (p->f7c == 3) {
        if (r == 1) {
            p->f7c = 4;
        }
    } else if (r == 0) {
        switch (p->f7c) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 6:
            break;
        case 4:
        case 5:
            p->f7c = 2;
            break;
        }
    }
    return 0;
}

}

s32 iSAL1_Channel_DS_PS2CalcAndSetVolume(UnkStruct_0205a500 *p) {
    s32 t;
    switch (p->f38) {
    case 0:
        break;
    case 2:
        Debug_Printf((const char *)data_02109d10);
        break;
    case 1:
        if (p->f34->f54 <= 1) {
            p->f60 = 0;
        }
        break;
    }
    p->f96 = (p->f60 + (*(UnkStruct_02109c68 *)&sChannelDsConstants).f8) >> 6;
    if (p->f96 < 0) {
        p->f96 = 0;
    } else if (p->f96 > 0x7f) {
        p->f96 = 0x7f;
    }
    SND_SetChannelPan(1 << p->f94, p->f96);
    SND_FlushCommand(0);
    t = p->f6e + p->f6c;
    if (t > 10000) {
        t = 10000;
    }
    p->f98 = SND_CalcChannelVolume(-(t / 100) << 3);
    ((void (*)(u32, u8, s32))SND_SetChannelVolume)(1 << p->f94, p->f98, p->f98 >> 8);
    SND_FlushCommand(0);
    return 0;
}

#pragma thumb reset

