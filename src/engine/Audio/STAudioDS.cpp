// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/STAudioDS.h"
#include "engine/Audio/AudioMemory.h"
#include "engine/Audio/STAudio.h"
#include "engine/Audio/iSAL1_AudioManager_DS.h"
#include "engine/Audio/iSAL1_Channel_DS.h"
#include "engine/Audio/iSAL1_Streamer_DS.h"

typedef struct UnkObj_0205ddf4 UnkObj_0205ddf4;

extern "C" void *_Znwm(u32 size);

#pragma thumb on

struct UnkObj_0205e4bc {
    virtual void v0();
    virtual void v1();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual BOOL v6();
};

extern "C" {

s32 STAudio_Create(u32 a, const char *name, s32 c) {
    UnkObj_0205e4bc *o;
    void *mem;
    if (((s32 (*)(u32, u32, u32, void *, void *, s8))STAudio_InitMemory)(a, 0x11800, 0x5f000, NULL, NULL, c)) {
        return 1;
    }
    mem = _Znwm(0x8224);
    o = (UnkObj_0205e4bc *)mem;
    if (mem != NULL) {
        o = ((UnkObj_0205e4bc * (*)(void *, void *, const char *))iSAL1_AudioManager_DS_ctor)(mem, data_0210a4ac, name);
    }
    if (o == NULL) {
        return 1;
    }
    if (o->v6()) {
        if (o != NULL) {
            o->v1();
        }
        return 1;
    }
    return STAudio_InitManager((UnkObj_0205ddf4 *)o, name, 0x10, 1);
}

}

void *STAudio_CreateChannel(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)(...))Audio_Alloc)(0xa0, 1, 0);
    if (t0 != 0) {
        t0 = ((s32 (*)(...))iSAL1_Channel_DS_ctor)(t0, p1, p2, ((s32)((s32)((u8 *)p0 + 0x8) << 0x18) >> 0x18));
    }
    return (void *)t0;
}

void *STAudio_CreateStreamer(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)(...))Audio_Alloc)(0x8220, 1, 0);
    if (t0 != 0) {
        t0 = ((s32 (*)(...))iSAL1_Streamer_DS_ctor)(t0, p1, p2, ((s32)((s32)p0 << 0x18) >> 0x18));
    }
    return (void *)t0;
}

#pragma thumb reset

