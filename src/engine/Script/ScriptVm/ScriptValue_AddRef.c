// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct { u8 *p; } UnkVal_func_0206c1e8;
struct UnkType_func_0206c1e8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(UnkVal_func_0206c1e8 v);
    virtual void v5(UnkVal_func_0206c1e8 v);
};
extern "C" UnkType_func_0206c1e8 *ScriptTypeHandler_FindForRef(u8 type);
extern "C" void VMRefString_AddRef(void *p);
#pragma thumb on
extern "C" void ScriptValue_AddRef(UnkVal_func_0206c1e8 v, u8 type) {
    if (type == 5) {
        VMRefString_AddRef(v.p - 2);
    } else {
        UnkType_func_0206c1e8 *t = ScriptTypeHandler_FindForRef(type);
        if (t != 0) {
            t->v4(v);
        }
    }
}
#pragma thumb reset
