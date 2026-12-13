// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct Obj_02058e10 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15();
    virtual void v16(); /* 0x58 */
};

extern "C" {
extern u8 data_02109680[];
s32 func_020594d4(Obj_02058e10 *p0, s32 p1, s32 p2);

Obj_02058e10 *func_02058e10(Obj_02058e10 *o, s32 a, s32 b) {
    func_020594d4(o, a, b);
    *(void **)o = data_02109680;
    o->v16();
    return o;
}
}

#pragma thumb reset
