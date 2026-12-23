// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w15/var.h"
struct UnkType_0206a0a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual BOOL v7(s32 a, s32 kind, UnkVar_w15 *out);
};
extern "C" UnkType_0206a0a0 *ScriptTypeHandler_Find(s32 type);
extern "C" s32 atoi(const char *s);
extern "C" void VMRefString_Release(void *p);
#pragma thumb on
extern "C" s32 ScriptVariant_ToInt(const UnkVar_w15 *v) {
    switch (v->b) {
    case 0:
        return 0;
    case 2:
        return v->a;
    case 3:
        return v->a;
    case 4:
        return v->a;
    case 1:
        return (s32)*(const float *)&v->a;
    case 5: {
        s32 r = atoi((const char *)v->a);
        VMRefString_Release((u8 *)v->a - 2);
        return r;
    }
    case 6:
        return atoi((const char *)v->a);
    default: {
        UnkType_0206a0a0 *t = ScriptTypeHandler_Find(*(const volatile s32 *)&v->b);
        UnkVar_w15 tmp;
        s32 r;
        tmp.a = 0;
        tmp.b = 0;
        if (!t->v7(v->a, 2, &tmp)) {
            ScriptVariant_dtor(&tmp);
            return 0;
        }
        r = tmp.a;
        ScriptVariant_dtor(&tmp);
        return r;
    }
    }
}
#pragma thumb reset
