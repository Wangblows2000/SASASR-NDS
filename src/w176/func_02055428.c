// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct Obj_02055428 {
    virtual void v0();
    virtual void v1();
};

struct Arg_02055428 {
    u8 pad[0xc];
    Obj_02055428 **val;
};

extern "C" void func_02053c04(Obj_02055428 *o);

extern "C" void func_02055428(s32 p0, Arg_02055428 *p1) {
    Obj_02055428 *o = p1->val[0];
    o->v1();
    func_02053c04(o);
}

#pragma thumb reset
