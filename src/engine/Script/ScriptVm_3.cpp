// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"
#include "engine/Audio/iSAL1_Streamer_DS.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct UnkHandle_0206b2f8 UnkHandle_0206b2f8;
typedef struct UnkHdr_0206b450 UnkHdr_0206b450;
typedef struct UnkVm_0206c950 UnkVm_0206c950;

struct UnkHdr_0206b450 {
    s32 count;
    ScriptVariant ents[1];
};

struct UnkHandle_0206b2f8 {
    u32 v;
};

extern "C" void _ZdlPv(void *p);

/* Division of the scripts: as in the original runtime x / 0 is x and x % 0 is 0. */
static inline s32 DivS32(s32 a, s32 b) { return b != 0 ? a / b : a; }
static inline u32 DivU32(u32 a, u32 b) { return b != 0 ? a / b : a; }
static inline s32 ModS32(s32 a, s32 b) { return b != 0 ? a % b : 0; }
static inline u32 ModU32(u32 a, u32 b) { return b != 0 ? a % b : 0; }

#pragma thumb on

void ScriptVm_PopToStackSlot(u8 *p0, s32 p1) {
    if ((s32)p1 != (*(u16 *)((u8 *)p0 + 0x16) - 0x1)) {
        ScriptValue_Release(*(UnkVal_func_0206c21c *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + ((s32)p1 << 2)), *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x10) + (s32)p1));
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + ((s32)p1 << 2)) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + ((*(u16 *)((u8 *)p0 + 0x16) - 0x1) << 2));
        *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x10) + (s32)p1) = *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x10) + (*(u16 *)((u8 *)p0 + 0x16) - 0x1));
    }
    *(u16 *)((u8 *)p0 + 0x16) = (*(u16 *)((u8 *)p0 + 0x16) - 0x1);
}

void ScriptVm_PopN(ScriptVm *vm, u32 n) {
    while (n-- != 0) {
        vm->top--;
        ScriptValue_Release(*(UnkVal_func_0206c21c *)&vm->values[vm->top], vm->types[vm->top]);
    }
}
#pragma thumb reset

struct UnkHandler_0206a738 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void ToString(ScriptVm *out, u32 v);
};
#pragma thumb on
extern "C" void ScriptVm_PrintVariant(ScriptVm *out, ScriptVariant *v) {
    switch (v->type) {
    case 1: {
        char buf[0x40];
        OS_SPrintf(buf, data_0210bf0c, *(float *)&v->value);
        ((void (*)(ScriptVm *, const char *))ScriptVm_Print)(out, buf);
        return;
    }
    case 2: {
        char buf[0x40];
        OS_SPrintf(buf, ((char *)data_0210bf04), v->value);
        ((void (*)(ScriptVm *, const char *))ScriptVm_Print)(out, buf);
        return;
    }
    case 3:
    case 4: {
        char buf[0x40];
        OS_SPrintf(buf, ((char *)data_0210bf08), v->value);
        ((void (*)(ScriptVm *, const char *))ScriptVm_Print)(out, buf);
        return;
    }
    case 0:
        ((void (*)(ScriptVm *, const char *))ScriptVm_Print)(out, data_0210bf10);
        return;
    case 5:
    case 6:
        ((void (*)(ScriptVm *, const char *))ScriptVm_Print)(out, (const char *)v->value);
        return;
    default: {
        UnkHandler_0206a738 *h = (UnkHandler_0206a738 *)ScriptTypeHandler_Find(*(volatile u32 *)&v->type);
        if (h != 0) {
            h->ToString(out, v->value);
            return;
        }
        ((void (*)(ScriptVm *, const char *))ScriptVm_Print)(out, data_0210bf18);
        return;
    }
    }
}

void ScriptOp_NegFloat(s32 p0) {
    float t0 = ScriptOp_PopFloat((void *)p0);
    ScriptVm_PushFloat((u8 *)p0, 0.0f - t0);
}

void ScriptOp_NegInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    ScriptVm_PushInt((u8 *)p0, -t0);
}

void ScriptOp_NegUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    ScriptVm_PushUint((u8 *)p0, -t0);
}

void ScriptOp_ToFloat(s32 p0) {
    float t0 = ScriptOp_PopFloat((void *)p0);
    ScriptVm_PushFloat((u8 *)p0, t0);
}

void ScriptOp_ToInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    ScriptVm_PushInt((u8 *)p0, t0);
}

void ScriptOp_ToUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    ScriptVm_PushUint((u8 *)p0, t0);
}

void ScriptOp_BitNotUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    ScriptVm_PushInt((u8 *)p0, ~t0);
}

void ScriptOp_BitNotFloat(s32 p0) {
    s32 t0 = (s32)ScriptOp_PopFloat((void *)p0);
    ScriptVm_PushInt((u8 *)p0, ~t0);
}

void ScriptOp_BitNotInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    ScriptVm_PushInt((u8 *)p0, ~t0);
}

void ScriptOp_MulFloat(s32 p0) {
    float t0 = ScriptOp_PopFloat((void *)p0);
    float t1 = ScriptOp_PopFloat((void *)p0);
    ScriptVm_PushFloat((u8 *)p0, t1 * t0);
}

void ScriptOp_MulInt(void *vm) {
    s32 a = ScriptOp_PopInt(vm);
    s32 b = ScriptOp_PopInt(vm);
    ScriptVm_PushInt((u8 *)vm, b * a);
}

void ScriptOp_MulUintInt(void *vm) {
    s32 a = ScriptOp_PopInt(vm);
    s32 b = ScriptOp_PopUint(vm);
    ScriptVm_PushUint((u8 *)vm, b * a);
}

void ScriptOp_MulUint(void *vm) {
    s32 a = ScriptOp_PopUint(vm);
    s32 b = ScriptOp_PopUint(vm);
    ScriptVm_PushUint((u8 *)vm, b * a);
}

void ScriptOp_MulIntUint(void *vm) {
    s32 a = ScriptOp_PopUint(vm);
    s32 b = ScriptOp_PopInt(vm);
    ScriptVm_PushUint((u8 *)vm, b * a);
}

void ScriptOp_DivFloat(s32 p0) {
    float t0 = ScriptOp_PopFloat((void *)p0);
    float t1 = ScriptOp_PopFloat((void *)p0);
    ScriptVm_PushFloat((u8 *)p0, t1 / t0);
}

void ScriptOp_DivInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    s32 t2 = DivS32(t1, t0);
    ScriptVm_PushInt((u8 *)p0, t2);
}

void ScriptOp_DivUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    s32 t2 = DivU32(t1, t0);
    ScriptVm_PushUint((u8 *)p0, t2);
}

void ScriptOp_DivUintInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    s32 t2 = DivU32(t1, t0);
    ScriptVm_PushUint((u8 *)p0, t2);
}

void ScriptOp_DivIntUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    s32 t2 = DivU32(t1, t0);
    ScriptVm_PushUint((u8 *)p0, t2);
}

void ScriptOp_ModInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    ScriptVm_PushInt((u8 *)p0, ModS32(t1, t0));
}

void ScriptOp_ModUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    ScriptVm_PushUint((u8 *)p0, ModU32(t1, t0));
}

void ScriptOp_ModUintInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    ScriptVm_PushUint((u8 *)p0, ModU32(t1, t0));
}

void ScriptOp_ModIntUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    ScriptVm_PushUint((u8 *)p0, ModU32(t1, t0));
}

void ScriptOp_AddFloat(s32 p0) {
    float t0 = ScriptOp_PopFloat((void *)p0);
    float t1 = ScriptOp_PopFloat((void *)p0);
    ScriptVm_PushFloat((u8 *)p0, t1 + t0);
}

void ScriptOp_AddInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    ScriptVm_PushInt((u8 *)p0, (t1 + t0));
}

void ScriptOp_AddUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    ScriptVm_PushUint((u8 *)p0, (t1 + t0));
}

#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
void ScriptOp_ConcatStringFloat(void *vm) {
    char buf[0x100];
    char tmp[0x40];
    ScriptVariant a;
    u32 la, n;
    float x = ScriptOp_PopFloat(vm);
    ScriptOp_PopString(&a, vm);
    la = strlen((const char *)a.value);
    n = ScriptVm_FormatFloat(tmp, x);
    memcpy(buf, (const char *)a.value, la);
    memcpy(buf + la, tmp, n + 1);
    ScriptVm_PushRefString((u8 *)vm, (s32)VMRefString_CreateWithLength(buf, la + n + 1));
    ScriptVariant_dtor((s32)&a);
}

void ScriptOp_AddUintInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    ScriptVm_PushUint((u8 *)p0, (t1 + t0));
}

#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
void ScriptOp_ConcatStringInt(void *vm) {
    char buf[0x100];
    char tmp[0x40];
    ScriptVariant a;
    u32 la, n;
    BOOL x = ScriptOp_PopInt(vm);
    ScriptOp_PopString(&a, vm);
    la = strlen((const char *)a.value);
    n = ScriptVm_FormatInt((s32)tmp, x);
    memcpy(buf, (const char *)a.value, la);
    memcpy(buf + la, tmp, n + 1);
    ScriptVm_PushRefString((u8 *)vm, (s32)VMRefString_CreateWithLength(buf, la + n + 1));
    ScriptVariant_dtor((s32)&a);
}

void ScriptOp_AddIntUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    ScriptVm_PushUint((u8 *)p0, (t1 + t0));
}

#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
void ScriptOp_ConcatStringUint(void *vm) {
    char buf[0x100];
    char tmp[0x40];
    ScriptVariant a;
    u32 la, n;
    s32 x = ScriptOp_PopUint(vm);
    ScriptOp_PopString(&a, vm);
    la = strlen((const char *)a.value);
    n = ScriptVm_FormatUint((s32)tmp, x);
    memcpy(buf, (const char *)a.value, la);
    memcpy(buf + la, tmp, n + 1);
    ScriptVm_PushRefString((u8 *)vm, (s32)VMRefString_CreateWithLength(buf, la + n + 1));
    ScriptVariant_dtor((s32)&a);
}
#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
void ScriptOp_ConcatFloatString(void *vm) {
    char buf[0x100];
    char tmp[0x40];
    ScriptVariant a;
    u32 la, n;
    ScriptOp_PopString(&a, vm);
    n = ScriptVm_FormatFloat(tmp, ScriptOp_PopFloat(vm));
    la = strlen((const char *)a.value);
    memcpy(buf, tmp, n);
    memcpy(buf + n, (const char *)a.value, la + 1);
    ScriptVm_PushRefString((u8 *)vm, (s32)VMRefString_CreateWithLength(buf, n + la + 1));
    ScriptVariant_dtor((s32)&a);
}
#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
void ScriptOp_ConcatIntString(void *vm) {
    char buf[0x100];
    char tmp[0x40];
    ScriptVariant a;
    u32 la, n;
    ScriptOp_PopString(&a, vm);
    n = ScriptVm_FormatInt((s32)tmp, ScriptOp_PopInt(vm));
    la = strlen((const char *)a.value);
    memcpy(buf, tmp, n);
    memcpy(buf + n, (const char *)a.value, la + 1);
    ScriptVm_PushRefString((u8 *)vm, (s32)VMRefString_CreateWithLength(buf, n + la + 1));
    ScriptVariant_dtor((s32)&a);
}
#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
void ScriptOp_ConcatUintString(void *vm) {
    char buf[0x100];
    char tmp[0x40];
    ScriptVariant a;
    u32 la, n;
    ScriptOp_PopString(&a, vm);
    n = ScriptVm_FormatUint((s32)tmp, ScriptOp_PopUint(vm));
    la = strlen((const char *)a.value);
    memcpy(buf, tmp, n);
    memcpy(buf + n, (const char *)a.value, la + 1);
    ScriptVm_PushRefString((u8 *)vm, (s32)VMRefString_CreateWithLength(buf, n + la + 1));
    ScriptVariant_dtor((s32)&a);
}

void ScriptOp_SubFloat(s32 p0) {
    float t0 = ScriptOp_PopFloat((void *)p0);
    float t1 = ScriptOp_PopFloat((void *)p0);
    ScriptVm_PushFloat((u8 *)p0, t1 - t0);
}

void ScriptOp_SubInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    ScriptVm_PushInt((u8 *)p0, (t1 - t0));
}

void ScriptOp_SubUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    ScriptVm_PushUint((u8 *)p0, (t1 - t0));
}

void ScriptOp_SubUintInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    ScriptVm_PushUint((u8 *)p0, (t1 - t0));
}

void ScriptOp_SubIntUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    ScriptVm_PushUint((u8 *)p0, (t1 - t0));
}

/* Scripts may shift by any amount. The original CPU used the low byte of the count, and counts of
 * 32 and more shifted everything out; C leaves those cases undefined. */
static inline u32 ShiftLeft(u32 v, s32 n) {
    return (u8)n < 32 ? v << (u8)n : 0;
}

static inline u32 ShiftRight(u32 v, s32 n) {
    return (u8)n < 32 ? v >> (u8)n : 0;
}

static inline s32 ShiftRightSigned(s32 v, s32 n) {
    return v >> ((u8)n < 32 ? (u8)n : 31);
}

void ScriptOp_ShiftLeftInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    if (t0 >= 0) {
        ScriptVm_PushInt((u8 *)p0, ShiftLeft(t1, t0));
        return;
    }
    ScriptVm_PushInt((u8 *)p0, ShiftRightSigned(t1, t0));
}

void ScriptOp_ShiftLeftUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    ScriptVm_PushUint((u8 *)p0, ShiftLeft(t1, t0));
}

void ScriptOp_ShiftLeftUintInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    if (t0 >= 0) {
        ScriptVm_PushUint((u8 *)p0, ShiftLeft(t1, t0));
        return;
    }
    ScriptVm_PushUint((u8 *)p0, ShiftRight(t1, t0));
}

void ScriptOp_ShiftLeftIntUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    ScriptVm_PushInt((u8 *)p0, ShiftLeft(t1, t0));
}

void ScriptOp_ShiftRightInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    if (t0 >= 0) {
        ScriptVm_PushInt((u8 *)p0, ShiftRightSigned(t1, t0));
        return;
    }
    ScriptVm_PushInt((u8 *)p0, ShiftLeft(t1, t0));
}

void ScriptOp_ShiftRightUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    ScriptVm_PushUint((u8 *)p0, ShiftRight(t1, t0));
}

void ScriptOp_ShiftRightUintInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    if (t0 >= 0) {
        ScriptVm_PushUint((u8 *)p0, ShiftRight(t1, t0));
        return;
    }
    ScriptVm_PushUint((u8 *)p0, ShiftLeft(t1, t0));
}

void ScriptOp_ShiftRightIntUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    ScriptVm_PushInt((u8 *)p0, ShiftRightSigned(t1, t0));
}

void ScriptOp_LessFloat(void *vm) {
    float a = ScriptOp_PopFloat(vm);
    float b = ScriptOp_PopFloat(vm);
    ScriptVm_PushInt((u8 *)vm, b < a);
}

void ScriptOp_LessInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    s32 v2 = 1;
    if (t1 >= t0) {
        v2 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v2);
}

void ScriptOp_LessUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    s32 v2 = 1;
    if ((u32)t1 >= (u32)t0) {
        v2 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v2);
}

void ScriptOp_LessEqualFloat(void *vm) {
    float a = ScriptOp_PopFloat(vm);
    float b = ScriptOp_PopFloat(vm);
    ScriptVm_PushInt((u8 *)vm, b <= a);
}

void ScriptOp_LessEqualInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    s32 v2 = 1;
    if (t1 > t0) {
        v2 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v2);
}

void ScriptOp_LessEqualUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    s32 v2 = 1;
    if ((u32)t1 > (u32)t0) {
        v2 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v2);
}

void ScriptOp_GreaterFloat(void *vm) {
    float a = ScriptOp_PopFloat(vm);
    float b = ScriptOp_PopFloat(vm);
    ScriptVm_PushInt((u8 *)vm, b > a);
}

void ScriptOp_GreaterInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    s32 v2 = 1;
    if (t1 <= t0) {
        v2 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v2);
}

void ScriptOp_GreaterUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    s32 v2 = 1;
    if ((u32)t1 <= (u32)t0) {
        v2 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v2);
}

void ScriptOp_GreaterEqualFloat(void *vm) {
    float a = ScriptOp_PopFloat(vm);
    float b = ScriptOp_PopFloat(vm);
    ScriptVm_PushInt((u8 *)vm, b >= a);
}

void ScriptOp_GreaterEqualInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    s32 v2 = 1;
    if (t1 < t0) {
        v2 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v2);
}

void ScriptOp_GreaterEqualUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    s32 v2 = 1;
    if ((u32)t1 < (u32)t0) {
        v2 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v2);
}

void ScriptOp_EqualFloat(void *vm) {
    float a = ScriptOp_PopFloat(vm);
    float b = ScriptOp_PopFloat(vm);
    ScriptVm_PushInt((u8 *)vm, b == a);
}

void ScriptOp_EqualInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    s32 v2 = 1;
    if (t1 != t0) {
        v2 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v2);
}

void ScriptOp_EqualUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    s32 v2 = 1;
    if (t1 != t0) {
        v2 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v2);
}

void ScriptOp_NotEqualFloat(void *vm) {
    float a = ScriptOp_PopFloat(vm);
    float b = ScriptOp_PopFloat(vm);
    ScriptVm_PushInt((u8 *)vm, b != a);
}

void ScriptOp_NotEqualInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    s32 v2 = 1;
    if (t1 == t0) {
        v2 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v2);
}

void ScriptOp_NotEqualUint(s32 p0) {
    s32 t0 = ScriptOp_PopUint((void *)p0);
    s32 t1 = ScriptOp_PopUint((void *)p0);
    s32 v2 = 1;
    if (t1 == t0) {
        v2 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v2);
}

void ScriptOp_BitAnd(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    ScriptVm_PushInt((u8 *)p0, (t1 & t0));
}

void ScriptOp_BitAndFloatInt(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = (s32)ScriptOp_PopFloat((void *)p0);
    ScriptVm_PushInt((u8 *)p0, (t1 & t0));
}

void ScriptOp_BitXor(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    ScriptVm_PushInt((u8 *)p0, (t1 ^ t0));
}

void ScriptOp_BitOr(s32 p0) {
    s32 t0 = ScriptOp_PopInt((void *)p0);
    s32 t1 = ScriptOp_PopInt((void *)p0);
    ScriptVm_PushInt((u8 *)p0, (t1 | t0));
}

s32 ScriptType_GetName(s32 p0) {
    s32 t0 = ScriptTypeHandler_Find(p0);
    if (t0 != 0) {
        s32 t1 = ScriptTypeHandler_GetName((u8 *)t0);
        return t1;
    }
    return *(u32 *)((u8 *)kScriptTypeNames + ((s32)p0 << 2));
}

s32 ScriptVariant_GetTypeName(u8 *p0) {
    return ScriptType_GetName(*(u32 *)((u8 *)p0 + 0x4));
}

void ScriptVm_ReportUnaryError(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ScriptOperator_GetInfo(p1);
    s32 t1 = ScriptVariant_GetTypeName((u8 *)p2);
    ScriptVm_Printf((void *)p0, (const char *)data_0210bf20, *(u32 *)((u8 *)t0 + 0xc), t1);
    ScriptVm_PushVariant((UnkVm_0206c5a0 *)p0, (const ScriptVariant *)((u8 *)&kScriptNil));
}

void ScriptVm_ReportBinaryError(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = ScriptVariant_GetTypeName((u8 *)p2);
    s32 t1 = ScriptOperator_GetInfo(p1);
    s32 t2 = ScriptVariant_GetTypeName((u8 *)p3);
    ScriptVm_Printf((void *)p0, (const char *)data_0210bf38, t0, *(u32 *)((u8 *)t1 + 0xc), t2);
    ScriptVm_PushVariant((UnkVm_0206c5a0 *)p0, (const ScriptVariant *)((u8 *)&kScriptNil));
}

u32 ScriptIp_ReadU32(s8 **pp) {
    s8 *p = *pp;
    u32 v;
    *pp = p + 4;
    v = 0;
    v |= (p[3] << 24) & 0xff000000;
    v |= (p[2] << 16) & 0x00ff0000;
    v |= (p[1] << 8) & 0x0000ff00;
    v |= (u8)p[0];
    return v;
}

s16 ScriptIp_ReadS16(s8 **pp) {
    s8 *p = *pp;
    *pp = p + 2;
    return (s16)((p[1] << 8) | (u8)p[0]);
}

s32 ScriptIp_ReadU8(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    *(u32 *)p0 = (*(u32 *)p0 + 0x1);
    return *(u8 *)t0;
}

float ScriptIp_ReadFloat(s8 **pp) {
    s8 *p = *pp;
    u32 v;
    *pp = p + 4;
    v = 0;
    v |= (p[3] << 24) & 0xff000000;
    v |= (p[2] << 16) & 0x00ff0000;
    v |= (p[1] << 8) & 0x0000ff00;
    v |= (u8)p[0];
    return *(float *)&v;
}

void ScriptIp_Skip(u8 *p0, s32 p1) {
    *(u32 *)p0 = (*(u32 *)p0 + (s32)p1);
}

void ScriptIp_Set(u8 *p0, s32 p1) {
    *(u32 *)p0 = p1;
}

#pragma thumb reset

struct UnkVal_0206b2f8_ScriptVm_SetNestedElement;
#pragma always_inline on
static inline void GetType_0206b2f8(ScriptVm *vm, s32 i, u32 *t) { *t = vm->types[i]; }
struct UnkVal_0206b2f8_ScriptVm_SetNestedElement {
    UnkHandle_0206b2f8 h;
    u32 type;
    UnkVal_0206b2f8_ScriptVm_SetNestedElement(ScriptVm *vm, s32 i) {
        s32 t;
        GetType_0206b2f8(vm, i, (u32 *)&t);
        h.v = vm->values[i];
        type = t;
        ((void (*)(UnkHandle_0206b2f8, u32))ScriptValue_AddRef)(h, t);
    }
    UnkVal_0206b2f8_ScriptVm_SetNestedElement(const UnkVal_0206b2f8_ScriptVm_SetNestedElement &o) {
        ScriptVariant_ctorCopy((ScriptVariant *)this, (const ScriptVariant *)&o);
    }
};
struct UnkHandler_0206b2f8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual BOOL Step(UnkHandle_0206b2f8 h, UnkVal_0206b2f8_ScriptVm_SetNestedElement *a, UnkVal_0206b2f8_ScriptVm_SetNestedElement *key);
    virtual void Finish(UnkHandle_0206b2f8 h, UnkVal_0206b2f8_ScriptVm_SetNestedElement *a, UnkVal_0206b2f8_ScriptVm_SetNestedElement *b);
};
#pragma thumb on
static inline BOOL StepOne_0206b2f8(UnkHandler_0206b2f8 *h, ScriptVm *vm, s32 idx, UnkVal_0206b2f8_ScriptVm_SetNestedElement &key) {
    UnkVal_0206b2f8_ScriptVm_SetNestedElement a(vm, idx);
    BOOL r = h->Step(key.h, &a, &key) == 0;
    ScriptVariant_dtor((s32)&a);
    return r;
}
extern "C" void ScriptVm_SetNestedElement(ScriptVm *vm, const UnkVal_0206b2f8_ScriptVm_SetNestedElement &k, s32 n) {
    UnkVal_0206b2f8_ScriptVm_SetNestedElement key(k);
    s32 idx = vm->top - 1;
    s32 i;
    s32 m = n - 1;
    for (i = 0; i < m; i++) {
        UnkHandler_0206b2f8 *h = (UnkHandler_0206b2f8 *)ScriptTypeHandler_Find(key.type);
        if (StepOne_0206b2f8(h, vm, idx, key)) {
            goto done;
        }
        idx--;
    }
    {
        UnkHandler_0206b2f8 *h = (UnkHandler_0206b2f8 *)ScriptTypeHandler_Find(key.type);
        UnkVal_0206b2f8_ScriptVm_SetNestedElement b(vm, idx);
        s32 j = idx - 1;
        UnkVal_0206b2f8_ScriptVm_SetNestedElement c(vm, j);
        h->Finish(key.h, &b, &c);
        ScriptVariant_dtor((s32)&c);
        ScriptVariant_dtor((s32)&b);
    }
done:
    ScriptVm_PopN(vm, n + 1);
    ScriptVariant_dtor((s32)&key);
}
#pragma thumb reset
#pragma always_inline reset

struct UnkType_0206b3bc {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(ScriptVariant *e);
};
#pragma thumb on
extern "C" void ScriptVariant_Relocate(ScriptVariant *e) {
    if (e->type & 0x80) {
        e->type &= 0x7f;
        switch (e->type) {
        case 5:
        case 6:
            e->value = (u32)((u8 *)e + e->value);
            break;
        default: {
            UnkType_0206b3bc *t = (UnkType_0206b3bc *)ScriptTypeHandler_Find(e->type);
            if (t != 0) {
                t->v24(e);
            }
            break;
        }
        }
    }
}

void ScriptVm_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)ScriptVm_vtable;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u16 *)((u8 *)p0 + 0x14) = 0;
    *(u16 *)((u8 *)p0 + 0x16) = 0;
    *(u16 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x24) = 0;
}

s32 ScriptVm_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)ScriptVm_vtable;
    ScriptVm_ClearProgram(p0);
    return (s32)p0;
}

s32 ScriptVm_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)ScriptVm_vtable;
    ScriptVm_ClearProgram(p0);
    _ZdlPv(p0);
    return (s32)p0;
}

s32 ScriptVm_dtorBase(u8 *p0) {
    *(u32 *)p0 = (u32)ScriptVm_vtable;
    ScriptVm_ClearProgram(p0);
    return (s32)p0;
}

void ScriptProgram_Relocate(ScriptProgram *o) {
    if (o->isRelocated == 0) {
        UnkHdr_0206b450 *h = (UnkHdr_0206b450 *)((u8 *)o + o->constantsOffset);
        s32 i;
        for (i = 0; i < h->count; i++) {
            ScriptVariant_Relocate(&h->ents[i]);
        }
        o->isRelocated = 1;
    }
}

void ScriptVm_SetProgram(u8 *p0, s32 p1) {
    ScriptVm_ClearStack((UnkVm_0206c85c *)p0);
    if (*(u32 *)((u8 *)p0 + 0x8) != 0) {
        ScriptVm_ReleaseGlobals((UnkVm_0206c950 *)p0);
    }
    ScriptVm_AssignProgram(p0, (u8 *)p1);
    *(u32 *)((u8 *)p0 + 0x4) = (*(u32 *)((u8 *)p0 + 0x8) + *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0xc));
    ScriptVm_AcquireGlobals((UnkVm_0206c8c0 *)p0);
}

void ScriptVm_unk_0206b4b0(void) {
}

void ScriptVm_ClearProgram(u8 *p0) {
    ScriptVm_ClearStack((UnkVm_0206c85c *)p0);
    if (*(u32 *)((u8 *)p0 + 0x8) != 0) {
        ScriptVm_ReleaseGlobals((UnkVm_0206c950 *)p0);
    }
    ScriptVm_AssignProgram(p0, 0);
}

#pragma thumb reset

