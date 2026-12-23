// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL1_Streamer.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/iSAL1_PlaybackItem.h"

extern "C" void _ZdlPv(void *p);

#pragma thumb on

struct UnkObj_020598a0 {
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

UnkObj_020598a0 *iSAL1_Streamer_ctor(UnkObj_020598a0 *o, s32 name, s32 manager) {
    iSAL1_PlaybackItem_ctorName((u8 *)o, name, manager);
    *(void **)o = iSAL1_Streamer_vtable;
    o->v16();
    o->f28 = ((s32 (*)(void *))Audio_HashString)(data_02109934);
    return o;
}
}

s32 iSAL1_Streamer_dtor(s32 p0) {
    ((s32 (*)(...))iSAL1_PlaybackItem_dtorBase)(p0);
    return (s32)p0;
}

s32 iSAL1_Streamer_deletingDtor(s32 p0) {
    ((s32 (*)(...))iSAL1_PlaybackItem_dtorBase)(p0);
    _ZdlPv((void *)p0);
    return (s32)p0;
}

s32 iSAL1_Streamer_dtorBase(s32 p0) {
    ((s32 (*)(...))iSAL1_PlaybackItem_dtorBase)(p0);
    return (s32)p0;
}

void iSAL1_Streamer_Reset(u8 *o) {
    *(s32 *)(o + 0x80) = 0;
    *(s32 *)(o + 0x84) = 0;
    *(s32 *)(o + 0x7c) = 0;
    *(u8 *)(o + 0x88) = 0;
}

s32 iSAL1_Streamer_GetState(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x7c);
}

void iSAL1_Streamer_SetLoop(s32 p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x88) = p1;
}

s32 iSAL1_Streamer_Acquire(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x7c) != 0) {
        return 0x11;
    }
    *(u32 *)((u8 *)p0 + 0x7c) = 1;
    return 0;
}

s32 iSAL1_Streamer_Release(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x7c);
    if (t0 == 0) {
        return 0x12;
    }
    if (t0 != 1) {
        return 0x14;
    }
    *(u32 *)((u8 *)p0 + 0x34) = 0;
    *(u32 *)((u8 *)p0 + 0x7c) = 0;
    return 0;
}

s32 iSAL1_Streamer_Open(u8 *p0, s32 p1) {
    if (*(u32 *)((u8 *)p0 + 0x7c) != 1) {
        return 1;
    }
    if ((s32)p1 == 0) {
        return 1;
    }
    if (*(u8 *)((u8 *)p1 + 0x57) == 0) {
        return 1;
    }
    return 0;
}

s32 iSAL1_Streamer_Close(iSAL1_Streamer *o) {
    switch (o->state) {
    case 0:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        return 0x16;
    case 1:
    case 2:
    case 5:
        break;
    }
    return 0;
}

s32 iSAL1_Streamer_Play(void) {
    return 0;
}

s32 iSAL1_Streamer_Stop(void) {
    return 0;
}

s32 iSAL1_Streamer_Pause(void) {
    return 0;
}

s32 iSAL1_Streamer_Resume(void) {
    return 0;
}

s32 iSAL1_Streamer_Update(s32 p0, s32 dt) {
    iSAL1_PlaybackItem_Update(p0, dt);
    return 0;
}

#pragma thumb reset

