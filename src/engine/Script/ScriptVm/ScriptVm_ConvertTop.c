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
extern "C" void ScriptValue_AddRef(UnkHandle_0206c790 h, u32 type);
extern "C" void ScriptVariant_dtor(UnkVal_0206c790 *v);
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
        ScriptValue_AddRef(tmp, t);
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
extern const char *kScriptTypeNames[];
extern char data_0210bfa0[];
extern char data_0210bfcc[];
extern UnkConv_0206c790 kScriptUnaryOps[][6];
extern "C" void ScriptVm_Printf(UnkVm_0206c790 *vm, const char *fmt, ...);
extern "C" void ScriptVm_PopN(UnkVm_0206c790 *vm, s32 n);
extern "C" void ScriptValue_AddRef(UnkHandle_0206c790 h, u32 type);
extern "C" void ScriptVariant_dtor(UnkVal_0206c790 *v);
extern "C" void ScriptVm_ReportUnaryError(UnkVm_0206c790 *vm, s32 k, UnkVal_0206c790 *v);
#pragma thumb on
extern "C" void ScriptVm_ConvertTop(UnkVm_0206c790 *vm, s32 t) {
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
        ScriptVm_Printf(vm, data_0210bfa0, kScriptTypeNames[cur]);
        return;
    case 0:
    default:
        ScriptVm_Printf(vm, data_0210bfcc, kScriptTypeNames[cur]);
        return;
    }
    conv = kScriptUnaryOps[k][cur];
    if (conv != 0) {
        conv(vm);
        return;
    }
    ScriptVm_PopN(vm, 1);
    {
        s32 j = vm->top - 1;
        UnkVal_0206c790 v(vm->vals[j], vm->types[j]);
        ScriptVm_ReportUnaryError(vm, k, &v);
        ScriptVariant_dtor(&v);
    }
}
#pragma thumb reset
