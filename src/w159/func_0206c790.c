// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkHandle_0206c790 {
    u32 v;
};
static inline UnkHandle_0206c790 MakeHandle_0206c790(u32 v) {
    UnkHandle_0206c790 h;
    h.v = v;
    return h;
}
static inline void Set_0206c790(u32 *p, u32 v) { *p = v; }
struct UnkVal_0206c790;
extern "C" void func_0206c1e8(UnkHandle_0206c790 h, u32 type);
extern "C" void func_0206c784(UnkVal_0206c790 *v);
#pragma always_inline on
struct UnkVal_0206c790 {
    UnkHandle_0206c790 h;
    u32 type;
    UnkVal_0206c790(u32 v, u32 t) {
        s32 x;
        Set_0206c790((u32 *)&x, v);
        h.v = x;
        type = t;
        UnkHandle_0206c790 tmp = h;
        func_0206c1e8(tmp, t);
    }
};
typedef struct UnkVm_0206c790 {
    u8 pad0[0xc];
    u32 *vals;
    u8 *types;
    u8 pad14[2];
    u16 top;
} UnkVm_0206c790;
typedef void (*UnkConv_0206c790)(UnkVm_0206c790 *vm);
extern const char *data_0210b000[];
extern char data_0210bfa0[];
extern char data_0210bfcc[];
extern UnkConv_0206c790 data_0210b1f8[][6];
extern "C" void func_0206ca1c(UnkVm_0206c790 *vm, const char *fmt, ...);
extern "C" void func_0206a708(UnkVm_0206c790 *vm, s32 n);
extern "C" void func_0206c1e8(UnkHandle_0206c790 h, u32 type);
extern "C" void func_0206c784(UnkVal_0206c790 *v);
extern "C" void func_0206b1dc(UnkVm_0206c790 *vm, s32 k, UnkVal_0206c790 *v);
#pragma thumb on
extern "C" void func_0206c790(UnkVm_0206c790 *vm, s32 t) {
    s32 cur;
    s32 k;
    UnkConv_0206c790 conv;
    if (t >= 7) {
        return;
    }
    cur = vm->types[vm->top - 1];
    if (t == cur) {
        return;
    }
    if (cur > 5) {
        cur--;
    }
    switch (t) {
    case 1:
        k = 2;
        break;
    case 2:
        k = 3;
        break;
    case 3:
        k = 4;
        break;
    case 5:
    case 6:
        k = 5;
        break;
    case 4:
        func_0206ca1c(vm, data_0210bfa0, data_0210b000[cur]);
        return;
    case 0:
    default:
        func_0206ca1c(vm, data_0210bfcc, data_0210b000[cur]);
        return;
    }
    conv = data_0210b1f8[k][cur];
    if (conv != 0) {
        conv(vm);
        return;
    }
    func_0206a708(vm, 1);
    {
        s32 j = vm->top - 1;
        UnkVal_0206c790 v(vm->vals[j], vm->types[j]);
        func_0206b1dc(vm, k, &v);
        func_0206c784(&v);
    }
}
#pragma thumb reset
