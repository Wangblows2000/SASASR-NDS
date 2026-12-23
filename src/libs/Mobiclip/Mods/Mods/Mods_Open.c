// cc: 2.0/sp2p3
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkVObj_0205f468 {
    virtual void v0();
    virtual void v1();
};

struct UnkObj_0205f468 {
    void *vt;
    u32 f4;
    u32 f8;
};

struct UnkObj2_0205f468;

extern "C" {

extern u8 ModsStream_vtable[];
extern u8 ModsFileStream_vtable[];

void *ModsFileStream_Alloc(u32 size);
BOOL ModsFileStream_Init(UnkObj_0205f468 *o, void *a);
void *ModsDecoder_Alloc(u32 size);
UnkObj2_0205f468 *ModsDecoder_ctor(void *p);
BOOL ModsDecoder_Open(UnkObj2_0205f468 *o2, UnkObj_0205f468 *o, void *b);
void ModsDecoder_dtor(UnkObj2_0205f468 *o2);
void ModsDecoder_Free(UnkObj2_0205f468 *o2);

static inline UnkObj_0205f468 *Base_0205f468(UnkObj_0205f468 *o) {
    o->vt = ModsStream_vtable;
    o->f4 = 0;
    o->f8 = 0;
    return o;
}

static inline UnkObj_0205f468 *Derived_0205f468(UnkObj_0205f468 *o) {
    Base_0205f468(o);
    o->vt = ModsFileStream_vtable;
    return o;
}

UnkObj2_0205f468 *Mods_Open(void *a, void *b) {
    UnkObj_0205f468 *o;
    UnkObj2_0205f468 *o2;
    o = (UnkObj_0205f468 *)ModsFileStream_Alloc(0x14);
    if (o != NULL) {
        o = Derived_0205f468(o);
    }
    if (o == NULL) {
        return 0;
    }
    if (!ModsFileStream_Init(o, a)) {
        if (o != NULL) {
            ((UnkVObj_0205f468 *)o)->v1();
        }
        return 0;
    }
    o2 = (UnkObj2_0205f468 *)ModsDecoder_Alloc(0xd4);
    if (o2 != NULL) {
        o2 = ModsDecoder_ctor(o2);
    }
    if (!ModsDecoder_Open(o2, o, b)) {
        if (o2 != NULL) {
            ModsDecoder_dtor(o2);
            ModsDecoder_Free(o2);
        }
        return 0;
    }
    return o2;
}

}
