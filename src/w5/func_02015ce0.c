// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w5/save.h>
struct UnkClass_02015ce0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BOOL v4();
};

#pragma thumb on
extern "C" BOOL func_02015ce0(UnkStruct_Save *p) {
    BOOL r;
    if (p->flag == 0) {
        if (((UnkClass_02015ce0 *)p->obj)->v4()) {
            r = func_02006868(data_021145d4, p->slots[p->cur]);
            if (r) {
                while (func_020069b0(data_021145d4)) {}
            }
            return r;
        }
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
