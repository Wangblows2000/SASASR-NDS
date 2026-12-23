// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL1_Item.h"
#include "engine/Audio/AudioHash.h"

#pragma thumb on

struct UnkObj_02058efc {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(s32 a); /* 0x10 */
    u8 pad4[0x24];
    s32 f28;
    s32 f2c;
};

extern "C" {

UnkObj_02058efc *iSAL1_Item_ctorName(UnkObj_02058efc *o, s32 a) {
    *(void **)o = iSAL1_Item_vtable;
    o->v04(a);
    o->f2c = 0;
    o->f28 = ((s32 (*)(void *))Audio_HashString)(data_0210970c);
    return o;
}
}

void iSAL1_Item_ctorId(u8 *o, s32 a) {
    *(void **)o = iSAL1_Item_vtable;
    *(s32 *)(o + 0x24) = a;
    *(u8 *)(o + 4) = 0;
    *(s32 *)(o + 0x2c) = 0;
}

void iSAL1_Item_dtor(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x24) = 0;
}

#pragma thumb reset

