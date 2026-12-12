// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkHandle_02069f08 {
    u32 v;
};
struct UnkVal_02069f08 {
    UnkHandle_02069f08 h;
    u32 type;
};
struct UnkHandler_02069f08 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Release(u32 v);
    virtual void v6();
    virtual BOOL Convert(u32 v, s32 type, UnkVal_02069f08 *out);
};
typedef struct {
    u8 pad0[0xc];
    u32 *vals;
    u8 *types;
    u8 pad14[2];
    u16 top;
} UnkVm_02069f08;
extern "C" UnkHandler_02069f08 *func_02069ba4(u32 type);
extern "C" void func_0206a50c(char *buf, u32 v);
extern "C" void func_0206a678(char *buf, u32 v);
extern "C" void func_0206a688(char *buf, u32 v);
extern "C" void func_0206c5e8(UnkHandle_02069f08 *h, u32 raw);
extern "C" void func_0206c1e8(UnkHandle_02069f08 h, u32 type);
extern "C" void func_0206c21c(UnkHandle_02069f08 h, u32 type);
extern "C" void func_0206c770(UnkVal_02069f08 *dst, const UnkVal_02069f08 *src);
extern "C" void func_0206c784(UnkVal_02069f08 *v);
extern "C" u32 func_0206c9c0(const char *s);
#pragma thumb on
extern "C" void func_02069f08(UnkVal_02069f08 *out, UnkVm_02069f08 *vm) {
    char buf[0x40];
    UnkVal_02069f08 tmp;
    UnkVal_02069f08 v;
    UnkHandle_02069f08 s;
    u32 i;
    u32 p;
    vm->top--;
    i = *(volatile u16 *)&vm->top;
    switch (vm->types[i]) {
    case 0:
        buf[0] = 0;
        break;
    case 1:
        func_0206a50c(buf, vm->vals[i]);
        break;
    case 2:
        func_0206a678(buf, vm->vals[i]);
        break;
    case 3:
        func_0206a688(buf, vm->vals[i]);
        break;
    case 4:
        out->h.v = vm->vals[i];
        out->type = 2;
        return;
    case 6:
        func_0206c5e8(&out->h, vm->vals[i]);
        out->type = 6;
        return;
    case 5:
        tmp.h.v = vm->vals[i];
        tmp.type = 5;
        func_0206c1e8(tmp.h, 5);
        func_0206c5e8(&s, vm->vals[vm->top]);
        func_0206c21c(s, vm->types[vm->top]);
        func_0206c770(out, &tmp);
        func_0206c784(&tmp);
        return;
    default: {
        UnkHandler_02069f08 *hd;
        buf[0] = 0;
        hd = func_02069ba4(vm->types[vm->top]);
        if (hd != 0) {
            v.h.v = 0;
            v.type = 0;
            if (hd->Convert(vm->vals[vm->top], 5, &v)) {
                hd->Release(vm->vals[vm->top]);
                func_0206c770(out, &v);
                func_0206c784(&v);
                return;
            }
            hd->Release(vm->vals[vm->top]);
            func_0206c784(&v);
        }
        break;
    }
    }
    p = func_0206c9c0(buf) + 2;
    out->h.v = p;
    out->type = 5;
    func_0206c1e8(out->h, 5);
}
#pragma thumb reset
