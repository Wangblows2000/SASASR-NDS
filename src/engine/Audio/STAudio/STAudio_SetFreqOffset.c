// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkVal_0205e214 {
    s32 v;
    UnkVal_0205e214(const UnkVal_0205e214 &o) : v(o.v) {}
};

struct UnkObj_0205e214 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(UnkVal_0205e214 a);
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

UnkObj_0205e214 *STAudio_FindSounder(u32 id);

s32 STAudio_SetFreqOffset(u32 id, UnkVal_0205e214 a) {
    UnkObj_0205e214 *o;
    if (sOwnsSramMemory.f4 == NULL) {
        return 1;
    }
    o = STAudio_FindSounder(id);
    if (o != NULL) {
        o->v7(a);
    }
    return 1;
}

}

#pragma thumb reset
