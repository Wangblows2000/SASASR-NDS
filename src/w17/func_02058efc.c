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
extern u8 data_021096f4[];
extern u8 data_0210970c[];
s32 func_0205603c(void *p);

UnkObj_02058efc *func_02058efc(UnkObj_02058efc *o, s32 a) {
    *(void **)o = data_021096f4;
    o->v04(a);
    o->f2c = 0;
    o->f28 = func_0205603c(data_0210970c);
    return o;
}
}

#pragma thumb reset
