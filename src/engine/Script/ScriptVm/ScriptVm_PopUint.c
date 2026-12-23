// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkVal_02069e2c {
    u32 a;
    u32 b;
};
struct UnkHandler_02069e2c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Release(u32 v);
    virtual void v6();
    virtual BOOL Convert(u32 v, s32 type, UnkVal_02069e2c *out);
};
typedef struct {
    u8 pad0[0xc];
    u32 *vals;
    u8 *types;
    u8 pad14[2];
    u16 top;
} UnkVm_02069e2c;
extern "C" UnkHandler_02069e2c *ScriptTypeHandler_Find(u32 type);
extern "C" s32 atoi(u32 s);
extern "C" void VMRefString_Release(u32 p);
extern "C" void ScriptVariant_dtor(UnkVal_02069e2c *v);
#pragma thumb on
extern "C" u32 ScriptVm_PopUint(UnkVm_02069e2c *vm) {
    u32 i;
    vm->top--;
    i = vm->top;
    switch (vm->types[i]) {
    case 0:
        return 0;
    case 1:
        return (u32)*(float *)&vm->vals[i];
    case 2:
        return vm->vals[i];
    case 3:
        return vm->vals[i];
    case 4:
        return vm->vals[i];
    case 5: {
        s32 n = atoi(vm->vals[i]);
        VMRefString_Release(vm->vals[vm->top] - 2);
        return n;
    }
    case 6:
        return atoi(vm->vals[i]);
    case 7:
        return 0;
    default: {
        UnkHandler_02069e2c *h = ScriptTypeHandler_Find(vm->types[i]);
        UnkVal_02069e2c v;
        s32 r;
        v.a = 0;
        v.b = 0;
        if (!h->Convert(vm->vals[vm->top], 3, &v)) {
            v.a = 0;
        }
        h->Release(vm->vals[vm->top]);
        r = v.a;
        ScriptVariant_dtor(&v);
        return r;
    }
    }
}
#pragma thumb reset
