// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205e4bc {
    virtual void v0();
    virtual void v1();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual BOOL v6();
};

extern "C" {

extern u8 data_0210a4ac[];

s32 STAudio_InitMemory(u32 a, u32 size1, u32 size2, void *buf1, void *buf2, s8 f);
void *_Znwm(u32 size);
UnkObj_0205e4bc *iSAL1_AudioManager_DS_ctor(void *o, void *tmpl, const char *name);
s32 STAudio_InitManager(UnkObj_0205e4bc *obj, const char *name, s32 n1, s32 n2);

s32 STAudio_Create(u32 a, const char *name, s32 c) {
    UnkObj_0205e4bc *o;
    void *mem;
    if (STAudio_InitMemory(a, 0x11800, 0x5f000, NULL, NULL, c)) {
        return 1;
    }
    mem = _Znwm(0x8224);
    o = (UnkObj_0205e4bc *)mem;
    if (mem != NULL) {
        o = iSAL1_AudioManager_DS_ctor(mem, data_0210a4ac, name);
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
    return STAudio_InitManager(o, name, 0x10, 1);
}

}

#pragma thumb reset
