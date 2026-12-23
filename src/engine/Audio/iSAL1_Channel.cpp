// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL1_Channel.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/iSAL1_PlaybackItem.h"

typedef struct UnkObj_0205971c UnkObj_0205971c;

extern "C" void _ZdlPv(void *p);

#pragma thumb on

struct UnkObj_0205895c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15();
    virtual void v16(); /* 0x58 */
    u8 pad4[0x24];
    s32 f28;
};

extern "C" {

UnkObj_0205895c *iSAL1_Channel_ctor(UnkObj_0205895c *o, s32 name, s32 manager) {
    iSAL1_PlaybackItem_ctorName((u8 *)o, name, manager);
    *(void **)o = iSAL1_Channel_vtable;
    o->v16();
    o->f28 = ((s32 (*)(void *))Audio_HashString)(data_0210960c);
    return o;
}
}

s32 iSAL1_Channel_dtor(s32 p0) {
    ((s32 (*)(...))iSAL1_PlaybackItem_dtorBase)(p0);
    return (s32)p0;
}

s32 iSAL1_Channel_deletingDtor(s32 p0) {
    ((s32 (*)(...))iSAL1_PlaybackItem_dtorBase)(p0);
    _ZdlPv((void *)p0);
    return (s32)p0;
}

s32 iSAL1_Channel_dtorBase(s32 p0) {
    ((s32 (*)(...))iSAL1_PlaybackItem_dtorBase)(p0);
    return (s32)p0;
}

void iSAL1_Channel_Reset(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x80) = 0;
    *(u32 *)((u8 *)p0 + 0x7c) = 0;
    *(u32 *)((u8 *)p0 + 0x34) = 0;
    *(u32 *)((u8 *)p0 + 0x88) = 0;
    *(u8 *)((u8 *)p0 + 0x84) = 0;
}

s32 iSAL1_Channel_SetLoop(iSAL1_Channel *o, u8 v) {
    switch (o->state) {
    case 0:
    case 1:
    case 2:
        o->isLooping = v;
        return 0;
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    return 0x1b;
}

s32 iSAL1_Channel_unk_020589f4(s32 p0) {
    *(u32 *)((u8 *)p0 + 0x88) = 0;
    return 0;
}

s32 iSAL1_Channel_IsPlaying(void) {
    return 0;
}

s32 iSAL1_Channel_IsPaused(void) {
    return 0;
}

s32 iSAL1_Channel_AttachData(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x7c);
    if (t0 == 0) {
        return 9;
    }
    if (t0 != 1) {
        return 0xb;
    }
    if (*(u32 *)((u8 *)p1 + 0x34) == 0) {
        return 0x1d;
    }
    if (*(u32 *)((u8 *)p1 + 0x38) == 0) {
        return 0x1e;
    }
    *(u32 *)((u8 *)p0 + 0x34) = (u32)p1;
    return 0;
}

s32 iSAL1_Channel_DetachData(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x7c);
    if (t0 == 1) {
        return 0xd;
    }
    if (t0 != 2) {
        return 0xe;
    }
    *(u32 *)((u8 *)p0 + 0x34) = 0;
    *(u32 *)((u8 *)p0 + 0x7c) = 1;
    return 0;
}

s32 iSAL1_Channel_GetState(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x7c);
}

s32 iSAL1_Channel_GetPlaybackType(s32 p0) {
    return *(s8 *)((u8 *)p0 + 0x38);
}

s32 iSAL1_Channel_unk_02058a60(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x88);
}

s32 iSAL1_Channel_Acquire(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x7c) != 0) {
        return 6;
    }
    *(u32 *)((u8 *)p0 + 0x7c) = 1;
    return 0;
}

s32 iSAL1_Channel_Release(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x7c);
    if (t0 == 0) {
        return 7;
    }
    if (t0 != 1) {
        return 0xc;
    }
    *(u32 *)((u8 *)p0 + 0x7c) = 0;
    return 0;
}

s32 iSAL1_Channel_Play(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x7c) = 3;
    *(u32 *)((u8 *)p0 + 0x80) = 1;
    return iSAL1_PlaybackItem_Play(p0);
}

s32 iSAL1_Channel_Stop(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x7c) = 2;
    *(u32 *)((u8 *)p0 + 0x80) = 3;
    return iSAL1_PlaybackItem_Stop();
}

s32 iSAL1_Channel_Pause(iSAL1_Channel *o) {
    ((void (*)(iSAL1_Channel *))iSAL1_PlaybackItem_Pause)(o);
    switch (o->state) {
    case 2:
        return 3;
    case 6:
        return 4;
    case 1:
        return 0x1c;
    }
    o->state = 6;
    o->transition = 4;
    return 0;
}

s32 iSAL1_Channel_Resume(u8 *p0) {
    iSAL1_PlaybackItem_Resume();
    if (*(u32 *)((u8 *)p0 + 0x7c) != 6) {
        return 5;
    }
    *(u32 *)((u8 *)p0 + 0x7c) = 4;
    return 0;
}

struct UnkObj_02058b10 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d();
    virtual void v1e();      /* 0x78 */
    virtual BOOL v1f();      /* 0x7c */
    virtual BOOL v20();      /* 0x80 */
    u8 pad4[0x78];
    s32 state;    /* 0x7c */
    s32 sub;      /* 0x80 */
};

extern "C" {

s32 iSAL1_Channel_Update(UnkObj_02058b10 *o) {
    BOOL a;
    BOOL b;
    switch (o->state) {
    case 0:
    case 1:
    case 2:
        return 0;
    }
    iSAL1_PlaybackItem_UpdateFromGroups((UnkObj_0205971c *)o);
    o->v1e();
    a = o->v1f();
    b = o->v20();
    if (a) {
        if (b) {
            switch (o->sub) {
            case 1:
            case 6:
                o->sub = 2;
                o->state = 4;
                break;
            case 0:
            case 2:
            case 3:
            case 5:
                break;
            case 4:
                o->sub = 5;
                o->state = 6;
                break;
            }
        } else {
            switch (o->sub) {
            case 1:
            case 6:
                o->sub = 2;
                o->state = 4;
                break;
            case 0:
            case 2:
            case 3:
            case 4:
            case 5:
                break;
            }
        }
    } else {
        if (b) {
            switch (o->sub) {
            case 4:
                o->sub = 5;
                o->state = 6;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 5:
            case 6:
                break;
            }
        } else {
            switch (o->sub) {
            case 2:
            case 3:
                o->sub = 0;
                o->state = 2;
                break;
            case 1:
                o->sub = 2;
                break;
            case 0:
            case 4:
            case 5:
            case 6:
                break;
            }
        }
    }
    return 0;
}
}

s32 iSAL1_Channel_ApplyVolume(iSAL1_Channel *o) {
    s32 r = iSAL1_PlaybackItem_ApplyVolume((u8 *)o);
    if (r != 0) {
        return r;
    }
    switch (o->state) {
    case 0:
    case 1:
        return 1;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    return 0;
}

s32 iSAL1_Channel_ApplyFreq(iSAL1_Channel *o) {
    s32 r = iSAL1_PlaybackItem_ApplyFreq((u8 *)o);
    if (r != 0) {
        return r;
    }
    switch (o->state) {
    case 0:
    case 1:
        return 1;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    return 0;
}

s32 iSAL1_Channel_ApplyPosition(iSAL1_Channel *o) {
    s32 r = iSAL1_PlaybackItem_ApplyPosition((u8 *)o);
    if (r != 0) {
        return r;
    }
    switch (o->state) {
    case 0:
    case 1:
        return 1;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    if (o->base.type == 0 || o->base.type == 3) {
        return 1;
    }
    return 0;
}

s32 iSAL1_Channel_ApplyPan(iSAL1_Channel *o) {
    s32 r = iSAL1_PlaybackItem_ApplyPan((u8 *)o);
    if (r != 0) {
        return r;
    }
    switch (o->state) {
    case 0:
    case 1:
        return 1;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    switch (o->base.type) {
    case 1:
    case 2:
    case 3:
        return 1;
    }
    return 0;
}

s32 iSAL1_Channel_unk_02058d0c(void) {
    return 1;
}

#pragma thumb reset

