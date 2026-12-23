// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkVal_0205e1b8 {
    s32 v;
    UnkVal_0205e1b8(const UnkVal_0205e1b8 &o) : v(o.v) {}
};

struct UnkObj_0205e1b8 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18();
    virtual void v19(u32 a, UnkVal_0205e1b8 b);
};

struct UnkStruct_02118b74 {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    void *f4;
};

extern "C" {

extern UnkStruct_02118b74 sOwnsSramMemory;

UnkObj_0205e1b8 *STAudio_FindSounder(u32 id);

s32 STAudio_SetParameter(u32 id, u32 a, UnkVal_0205e1b8 b) {
    UnkObj_0205e1b8 *o;
    if (sOwnsSramMemory.f4 == NULL) {
        return 1;
    }
    o = STAudio_FindSounder(id);
    if (o != NULL) {
        o->v19(a, b);
    }
    return 1;
}

}

#pragma thumb reset
