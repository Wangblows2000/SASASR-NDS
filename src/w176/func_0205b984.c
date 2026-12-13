// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct Obj_0205b984 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d();
    virtual void v0e(); /* 0x38 */
};

extern "C" {
s32 func_0205989c(Obj_0205b984 *o);

s32 func_0205b984(Obj_0205b984 *o) {
    func_0205989c(o);
    o->v0e();
    return 0;
}
}

#pragma thumb reset
