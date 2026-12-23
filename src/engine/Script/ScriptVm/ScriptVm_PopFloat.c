// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkVal_02069bb0 {
    u32 a;
    u32 b;
};
struct UnkHandler_02069bb0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Release(u32 v);
    virtual void v6();
    virtual BOOL Convert(u32 v, s32 type, UnkVal_02069bb0 *out);
};
typedef struct {
    u8 pad0[0xc];
    u32 *vals;
    u8 *types;
    u8 pad14[2];
    u16 top;
} UnkVm_02069bb0;
extern "C" UnkHandler_02069bb0 *ScriptTypeHandler_Find(u32 type);
extern "C" double atof(u32 s);
extern "C" void VMRefString_Release(u32 p);
extern "C" void ScriptVariant_dtor(UnkVal_02069bb0 *v);
#pragma thumb on
extern "C" float ScriptVm_PopFloat(UnkVm_02069bb0 *vm) {
    u32 i;
    vm->top--;
    i = vm->top;
    switch (vm->types[i]) {
    case 0:
        return 0.0f;
    case 1:
        return *(float *)&vm->vals[i];
    case 2:
        return (float)(s32)vm->vals[i];
    case 3:
        return (float)vm->vals[i];
    case 4:
        return (float)vm->vals[i];
    case 5: {
        float f = (float)atof(vm->vals[i]);
        VMRefString_Release(vm->vals[vm->top] - 2);
        return f;
    }
    case 6:
        return (float)atof(vm->vals[i]);
    default: {
        UnkHandler_02069bb0 *h = ScriptTypeHandler_Find(vm->types[i]);
        UnkVal_02069bb0 v;
        float r;
        v.a = 0;
        v.b = 0;
        if (!h->Convert(vm->vals[vm->top], 1, &v)) {
            v.a = 0;
        }
        h->Release(vm->vals[vm->top]);
        r = *(float *)&v.a;
        ScriptVariant_dtor(&v);
        return r;
    }
    }
}
#pragma thumb reset
