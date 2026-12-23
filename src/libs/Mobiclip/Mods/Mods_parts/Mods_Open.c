// cc: 2.0/sp2p3
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "libs/Mobiclip/Mods/Mods.h"
#include "libs/Mobiclip/Mods/ModsDecoder.h"
#include "libs/Mobiclip/Mods/ModsFileStream.h"

struct UnkVObj_0205f468 {
    virtual void v0();
    virtual void v1();
};

extern "C" {

static inline ModsFileStream *Base_0205f468(ModsFileStream *o) {
    o->base.vtable = (void **)ModsStream_vtable;
    o->base.size = 0;
    o->base.pos = 0;
    return o;
}

static inline ModsFileStream *Derived_0205f468(ModsFileStream *o) {
    Base_0205f468(o);
    o->base.vtable = (void **)ModsFileStream_vtable;
    return o;
}

ModsDecoder *Mods_Open(void *a, void *b) {
    ModsFileStream *o;
    ModsDecoder *o2;
    o = (ModsFileStream *)((void * (*)(u32))ModsFileStream_Alloc)(0x14);
    if (o != NULL) {
        o = Derived_0205f468(o);
    }
    if (o == NULL) {
        return 0;
    }
    if (!((BOOL (*)(ModsFileStream *, void *))ModsFileStream_Init)(o, a)) {
        if (o != NULL) {
            ((UnkVObj_0205f468 *)o)->v1();
        }
        return 0;
    }
    o2 = (ModsDecoder *)((void * (*)(u32))ModsDecoder_Alloc)(0xd4);
    if (o2 != NULL) {
        o2 = ((ModsDecoder * (*)(void *))ModsDecoder_ctor)(o2);
    }
    if (!((BOOL (*)(ModsDecoder *, ModsFileStream *, void *))ModsDecoder_Open)(o2, o, b)) {
        if (o2 != NULL) {
            ModsDecoder_dtor((s32)o2);
            ((void (*)(ModsDecoder *))ModsDecoder_Free)(o2);
        }
        return 0;
    }
    return o2;
}

}
