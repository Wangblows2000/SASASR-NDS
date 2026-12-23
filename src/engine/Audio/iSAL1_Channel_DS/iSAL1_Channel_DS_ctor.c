// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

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
extern u8 iSAL1_Channel_DS_vtable[];
void iSAL1_Channel_ctor(UnkObj_0205a230 *o);

UnkObj_0205a230 *iSAL1_Channel_DS_ctor(UnkObj_0205a230 *o, s32 a, s32 b, s8 ch) {
    iSAL1_Channel_ctor(o);
    *(void **)o = iSAL1_Channel_DS_vtable;
    o->v16();
    o->f94 = ch;
    return o;
}
}

#pragma thumb reset
