// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkVal_02069d68 {
    u32 a;
    u32 b;
};
struct UnkHandler_02069d68 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Release(u32 v);
    virtual void v6();
    virtual BOOL Convert(u32 v, s32 type, UnkVal_02069d68 *out);
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual BOOL ToBool(u32 v);
};
typedef struct {
    u8 pad0[0xc];
    u32 *vals;

    u8 *types;
    u8 pad14[2];
    u16 top;
} UnkVm_02069d68;
extern "C" UnkHandler_02069d68 *func_02069ba4(u32 type);
extern "C" void func_0206c5d4(u32 p);
extern "C" void func_0206c784(UnkVal_02069d68 *v);
#pragma thumb on
extern "C" BOOL func_02069d68(UnkVm_02069d68 *vm) {
    u32 i;
    vm->top--;
    i = vm->top;
    switch (vm->types[i]) {
    case 0:
        return FALSE;
    case 1: {
        float f = *(float *)&vm->vals[i];
        BOOL r = FALSE;
        if (f) {
            r = TRUE;
        }
        return r;
    }
    case 2:
    case 3:
        return vm->vals[i] != 0 ? TRUE : FALSE;
    case 4:
        return vm->vals[i] != 0 ? TRUE : FALSE;
    case 5: {
        char *s = (char *)vm->vals[i];
        BOOL r = FALSE;
        if (s[0] != 0) {
            r = TRUE;
        }
        func_0206c5d4((u32)(s - 2));
        return r;
    }
    case 6:
        return ((char *)vm->vals[i])[0] != 0 ? TRUE : FALSE;
    default: {
        UnkHandler_02069d68 *h = func_02069ba4(vm->types[i]);
        BOOL r = h->ToBool(vm->vals[vm->top]);
        h->Release(vm->vals[vm->top]);
        return r;
    }
    }
}
#pragma thumb reset
