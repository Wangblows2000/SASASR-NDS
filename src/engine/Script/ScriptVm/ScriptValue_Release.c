// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct { u8 *p; } UnkVal_func_0206c21c;
struct UnkType_func_0206c21c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(UnkVal_func_0206c21c v);
    virtual void v5(UnkVal_func_0206c21c v);
};
extern "C" UnkType_func_0206c21c *ScriptTypeHandler_FindForRef(u8 type);
extern "C" void VMRefString_Release(void *p);
#pragma thumb on
extern "C" void ScriptValue_Release(UnkVal_func_0206c21c v, u8 type) {
    if (type == 5) {
        VMRefString_Release(v.p - 2);
    } else {
        UnkType_func_0206c21c *t = ScriptTypeHandler_FindForRef(type);
        if (t != 0) {
            t->v5(v);
        }
    }
}
#pragma thumb reset
