// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_02058efc {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(s32 a); /* 0x10 */
    u8 pad4[0x24];
    s32 f28;
    s32 f2c;
};

extern "C" {
extern u8 iSAL1_Item_vtable[];
extern u8 data_0210970c[];
s32 Audio_HashString(void *p);

UnkObj_02058efc *iSAL1_Item_ctorName(UnkObj_02058efc *o, s32 a) {
    *(void **)o = iSAL1_Item_vtable;
    o->v04(a);
    o->f2c = 0;
    o->f28 = Audio_HashString(data_0210970c);
    return o;
}
}

#pragma thumb reset
