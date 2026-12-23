// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"
#include "engine/Core/Lookup2Hash.h"
#include "engine/Script/ScriptHeap.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/MSL/math/s_fabs.h"
#include "libs/MSL/math/w_log10.h"
#include "libs/MSL/math/w_pow.h"
#include "libs/NitroSDK/os/os_printf.h"

struct UnkHandler_02069e2c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Release(u32 v);
    virtual void v6();
    virtual BOOL Convert(u32 v, s32 type, ScriptVariant *out);
};
#pragma thumb on
extern "C" u32 ScriptVm_PopUint(ScriptVm *vm) {
    u32 i;
    vm->top--;
    i = vm->top;
    switch (vm->types[i]) {
    case 0:
        return 0;
    case 1:
        return (u32)*(float *)&vm->values[i];
    case 2:
        return vm->values[i];
    case 3:
        return vm->values[i];
    case 4:
        return vm->values[i];
    case 5: {
        s32 n = ((s32 (*)(u32))atoi)(vm->values[i]);
        VMRefString_Release((u8 *)(vm->values[vm->top] - 2));
        return n;
    }
    case 6:
        return ((s32 (*)(u32))atoi)(vm->values[i]);
    case 7:
        return 0;
    default: {
        UnkHandler_02069e2c *h = (UnkHandler_02069e2c *)ScriptTypeHandler_Find(vm->types[i]);
        ScriptVariant v;
        s32 r;
        v.value = 0;
        v.type = 0;
        if (!h->Convert(vm->values[vm->top], 3, &v)) {
            v.value = 0;
        }
        h->Release(vm->values[vm->top]);
        r = v.value;
        ScriptVariant_dtor((s32)&v);
        return r;
    }
    }
}
#pragma thumb reset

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
#pragma thumb on
extern "C" void ScriptVm_PopString(UnkVal_02069f08 *out, ScriptVm *vm) {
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
        ((void (*)(char *, u32))ScriptVm_FormatFloat)(buf, vm->values[i]);
        break;
    case 2:
        ScriptVm_FormatInt((s32)buf, vm->values[i]);
        break;
    case 3:
        ScriptVm_FormatUint((s32)buf, vm->values[i]);
        break;
    case 4:
        out->h.v = vm->values[i];
        out->type = 2;
        return;
    case 6:
        ScriptValue_ctorPointer((u8 *)&out->h, vm->values[i]);
        out->type = 6;
        return;
    case 5:
        tmp.h.v = vm->values[i];
        tmp.type = 5;
        ((void (*)(UnkHandle_02069f08, u32))ScriptValue_AddRef)(tmp.h, 5);
        ScriptValue_ctorPointer((u8 *)&s, vm->values[vm->top]);
        ((void (*)(UnkHandle_02069f08, u32))ScriptValue_Release)(s, vm->types[vm->top]);
        ScriptVariant_ctorCopy((ScriptVariant *)out, (const ScriptVariant *)&tmp);
        ScriptVariant_dtor((s32)&tmp);
        return;
    default: {
        UnkHandler_02069f08 *hd;
        buf[0] = 0;
        hd = (UnkHandler_02069f08 *)ScriptTypeHandler_Find(vm->types[vm->top]);
        if (hd != 0) {
            v.h.v = 0;
            v.type = 0;
            if (hd->Convert(vm->values[vm->top], 5, &v)) {
                hd->Release(vm->values[vm->top]);
                ScriptVariant_ctorCopy((ScriptVariant *)out, (const ScriptVariant *)&v);
                ScriptVariant_dtor((s32)&v);
                return;
            }
            hd->Release(vm->values[vm->top]);
            ScriptVariant_dtor((s32)&v);
        }
        break;
    }
    }
    p = ((u32 (*)(const char *))VMRefString_Create)(buf) + 2;
    out->h.v = p;
    out->type = 5;
    ((void (*)(UnkHandle_02069f08, u32))ScriptValue_AddRef)(out->h, 5);
}

void ScriptVm_PopVariant(u8 *p0, u8 *p1) {
    *(u16 *)((u8 *)p1 + 0x16) = (*(u16 *)((u8 *)p1 + 0x16) - 0x1);
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    ((s32 (*)(...))ScriptVariant_SetValue)(p0, (*(u32 *)((u8 *)p1 + 0xc) + (*(u16 *)((u8 *)p1 + 0x16) << 2)), *(u8 *)((u8 *)*(u32 *)((u8 *)p1 + 0x10) + *(u16 *)((u8 *)p1 + 0x16)), *(u16 *)((u8 *)p1 + 0x16));
    ((s32 (*)(...))ScriptValue_Release)(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + (*(u16 *)((u8 *)p1 + 0x16) << 2)), *(u8 *)((u8 *)*(u32 *)((u8 *)p1 + 0x10) + *(u16 *)((u8 *)p1 + 0x16)), *(u16 *)((u8 *)p1 + 0x16));
}

void ScriptVm_PopFloatThunk(void) {
    ((s32 (*)(...))ScriptVm_PopFloat)();
}

void ScriptVm_PopIntThunk(void) {
    ((s32 (*)(...))ScriptVm_PopInt)();
}

void ScriptVm_PopBoolThunk(void) {
    ((s32 (*)(...))ScriptVm_PopBool)();
}

void ScriptVm_PopUintThunk(void) {
    ((s32 (*)(...))ScriptVm_PopUint)();
}

#pragma thumb reset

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
        s32 r = ((s32 (*)(const char *))atoi)((const char *)v->a);
        VMRefString_Release((u8 *)v->a - 2);
        return r;
    }
    case 6:
        return ((s32 (*)(const char *))atoi)((const char *)v->a);
    default: {
        UnkType_0206a0a0 *t = (UnkType_0206a0a0 *)ScriptTypeHandler_Find(*(const volatile s32 *)&v->b);
        UnkVar_w15 tmp;
        s32 r;
        tmp.a = 0;
        tmp.b = 0;
        if (!t->v7(v->a, 2, &tmp)) {
            ScriptVariant_dtor((s32)&tmp);
            return 0;
        }
        r = tmp.a;
        ScriptVariant_dtor((s32)&tmp);
        return r;
    }
    }
}

void ScriptOp_PopInt(void) {
    ScriptVm_PopIntThunk();
}

void ScriptOp_PopFloat(void) {
    ScriptVm_PopFloatThunk();
}

void ScriptOp_PopUint(void) {
    ScriptVm_PopUintThunk();
}

void ScriptOp_PopString(void) {
    ((s32 (*)(...))ScriptVm_PopString)();
}

void ScriptOp_PopBool(void) {
    ScriptVm_PopBoolThunk();
}

void ScriptVm_Alloc(s32 p0, s32 p1, s32 p2) {
    ((s32 (*)(...))ScriptHeap_Alloc)(p1, p2, p2);
}

void ScriptVm_Free(s32 p0, s32 p1) {
    ((s32 (*)(...))ScriptHeap_Free)(p1, p1);
}

void ScriptOp_Nop(void) {
}

void ScriptOp_Not(s32 p0) {
    s32 t0 = ((s32 (*)(...))ScriptOp_PopBool)();
    s32 v1 = 1;
    if (t0 != 0) {
        v1 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v1);
}

#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
void ScriptOp_ToString(void *vm) {
    ScriptVariant t;
    ((void (*)(ScriptVariant *, void *))ScriptOp_PopString)(&t, vm);
    ScriptVm_PushVariant((UnkVm_0206c5a0 *)vm, &t);
    ScriptVariant_dtor((s32)&t);
}
#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
void ScriptOp_ToHash(void *vm) {
    ScriptVariant t;
    const char *s;
    ((void (*)(ScriptVariant *, void *))ScriptOp_PopString)(&t, vm);
    s = (const char *)t.value;
    ScriptVm_PushUint((u8 *)vm, Hash_Lookup2((const u8 *)s, strlen(s), 0x04c11db7));
    ScriptVariant_dtor((s32)&t);
}

void ScriptOp_LessIntUint(s32 p0) {
    s32 t0 = ((s32 (*)(...))ScriptOp_PopUint)();
    s32 t1 = ((s32 (*)(...))ScriptOp_PopInt)(p0);
    s32 v2 = t1;
    if (t1 < 0) {
        v2 = 0;
    }
    s32 v3 = 1;
    if ((u32)v2 >= (u32)t0) {
        v3 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v3);
}

void ScriptOp_LessUintInt(s32 p0) {
    s32 t0 = ((s32 (*)(...))ScriptOp_PopInt)();
    s32 t1 = ((s32 (*)(...))ScriptOp_PopUint)(p0);
    s32 v2 = t0;
    if (t0 < 0) {
        v2 = 0;
    }
    s32 v3 = 1;
    if ((u32)t1 >= (u32)v2) {
        v3 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v3);
}

void ScriptOp_LessEqualIntUint(s32 p0) {
    s32 t0 = ((s32 (*)(...))ScriptOp_PopUint)();
    s32 t1 = ((s32 (*)(...))ScriptOp_PopInt)(p0);
    s32 v2 = t1;
    if (t1 < 0) {
        v2 = 0;
    }
    s32 v3 = 1;
    if ((u32)v2 > (u32)t0) {
        v3 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v3);
}

void ScriptOp_LessEqualUintInt(s32 p0) {
    s32 t0 = ((s32 (*)(...))ScriptOp_PopInt)();
    s32 t1 = ((s32 (*)(...))ScriptOp_PopUint)(p0);
    s32 v2 = t0;
    if (t0 < 0) {
        v2 = 0;
    }
    s32 v3 = 1;
    if ((u32)t1 > (u32)v2) {
        v3 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v3);
}

void ScriptOp_GreaterIntUint(s32 p0) {
    s32 t0 = ((s32 (*)(...))ScriptOp_PopUint)();
    s32 t1 = ((s32 (*)(...))ScriptOp_PopInt)(p0);
    s32 v2 = t1;
    if (t1 < 0) {
        v2 = 0;
    }
    s32 v3 = 1;
    if ((u32)v2 <= (u32)t0) {
        v3 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v3);
}

void ScriptOp_GreaterUintInt(s32 p0) {
    s32 t0 = ((s32 (*)(...))ScriptOp_PopInt)();
    s32 t1 = ((s32 (*)(...))ScriptOp_PopUint)(p0);
    s32 v2 = t0;
    if (t0 < 0) {
        v2 = 0;
    }
    s32 v3 = 1;
    if ((u32)t1 <= (u32)v2) {
        v3 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v3);
}

void ScriptOp_GreaterEqualIntUint(s32 p0) {
    s32 t0 = ((s32 (*)(...))ScriptOp_PopUint)();
    s32 t1 = ((s32 (*)(...))ScriptOp_PopInt)(p0);
    s32 v2 = t1;
    if (t1 < 0) {
        v2 = 0;
    }
    s32 v3 = 1;
    if ((u32)v2 < (u32)t0) {
        v3 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v3);
}

void ScriptOp_GreaterEqualUintInt(s32 p0) {
    s32 t0 = ((s32 (*)(...))ScriptOp_PopInt)();
    s32 t1 = ((s32 (*)(...))ScriptOp_PopUint)(p0);
    s32 v2 = t0;
    if (t0 < 0) {
        v2 = 0;
    }
    s32 v3 = 1;
    if ((u32)t1 < (u32)v2) {
        v3 = 0;
    }
    ScriptVm_PushInt((u8 *)p0, v3);
}

#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
void ScriptOp_EqualString(void *vm) {
    ScriptVariant a;
    ScriptVariant b;
    ((void (*)(ScriptVariant *, void *))ScriptOp_PopString)(&a, vm);
    ((void (*)(ScriptVariant *, void *))ScriptOp_PopString)(&b, vm);
    ScriptVm_PushInt((u8 *)vm, strcmp((const char *)b.value, (const char *)a.value) == 0);
    ScriptVariant_dtor((s32)&b);
    ScriptVariant_dtor((s32)&a);
}
#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
void ScriptOp_NotEqualString(void *vm) {
    ScriptVariant a;
    ScriptVariant b;
    ((void (*)(ScriptVariant *, void *))ScriptOp_PopString)(&a, vm);
    ((void (*)(ScriptVariant *, void *))ScriptOp_PopString)(&b, vm);
    ScriptVm_PushInt((u8 *)vm, strcmp((const char *)b.value, (const char *)a.value) != 0);
    ScriptVariant_dtor((s32)&b);
    ScriptVariant_dtor((s32)&a);
}

void ScriptOp_LogicalAnd(void *vm) {
    BOOL a = ((BOOL (*)(void *))ScriptOp_PopInt)(vm);
    BOOL b = ((BOOL (*)(void *))ScriptOp_PopInt)(vm);
    ScriptVm_PushInt((u8 *)vm, a && b);
}

void ScriptOp_LogicalOr(void *vm) {
    BOOL a = ((BOOL (*)(void *))ScriptOp_PopInt)(vm);
    BOOL b = ((BOOL (*)(void *))ScriptOp_PopInt)(vm);
    ScriptVm_PushInt((u8 *)vm, a || b);
}
#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
void ScriptOp_ConcatNilString(void *vm) {
    char buf[0x80];
    ScriptVariant a;
    ScriptVariant b;
    const char *sb;
    u32 lb, la;
    ((void (*)(ScriptVariant *, void *))ScriptOp_PopString)(&a, vm);
    ((void (*)(ScriptVariant *, void *))ScriptOp_PopString)(&b, vm);
    sb = (const char *)b.value;
    lb = strlen(sb);
    la = strlen((const char *)a.value);
    memcpy(buf, sb, lb);
    memcpy(buf + lb, (const char *)a.value, la + 1);
    ScriptVm_PushRefString((u8 *)vm, (s32)VMRefString_CreateWithLength(buf, lb + la + 1));
    ScriptVariant_dtor((s32)&b);
    ScriptVariant_dtor((s32)&a);
}
#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
void ScriptOp_ConcatString(void *vm) {
    char buf[0x100];
    ScriptVariant a;
    ScriptVariant b;
    const char *sb;
    u32 lb, la;
    ((void (*)(ScriptVariant *, void *))ScriptOp_PopString)(&a, vm);
    ((void (*)(ScriptVariant *, void *))ScriptOp_PopString)(&b, vm);
    sb = (const char *)b.value;
    lb = strlen(sb);
    la = strlen((const char *)a.value);
    memcpy(buf, sb, lb);
    memcpy(buf + lb, (const char *)a.value, la + 1);
    ScriptVm_PushRefString((u8 *)vm, (s32)VMRefString_CreateWithLength(buf, lb + la + 1));
    ScriptVariant_dtor((s32)&b);
    ScriptVariant_dtor((s32)&a);
}

void ScriptOp_False(s32 p0) {
    ((s32 (*)(...))ScriptOp_PopInt)();
    ((s32 (*)(...))ScriptOp_PopInt)(p0);
    ScriptVm_PushInt((u8 *)p0, 0);
}

void ScriptOp_True(s32 p0) {
    ((s32 (*)(...))ScriptOp_PopInt)();
    ((s32 (*)(...))ScriptOp_PopInt)(p0);
    ScriptVm_PushInt((u8 *)p0, 1);
}

void ScriptOp_Nil(s32 p0) {
    ((s32 (*)(...))ScriptOp_PopInt)();
    ((s32 (*)(...))ScriptOp_PopInt)(p0);
    ScriptVm_PushVariant((UnkVm_0206c5a0 *)p0, (const ScriptVariant *)((u8 *)&kScriptNil));
}

int ScriptVm_FormatFloat(char *buf, float x)
{
    int e;
    int digits = 6;
    int dot = 0;
    float m;
    float l;
    int n;
    int i;

    if (x == 0.0f || x == -0.0f) {
        m = 0.0f;
        digits = 2;
        x = 0.0f;
        e = 0;
    } else {
        l = (float)((double (*)(double))log10)((float)fabs(x));
        if (l < 0.0f)
            e = (int)l - 1;
        else
            e = (int)l;
        if (e <= 0 && e >= -3) {
            digits = 6 - e;
            m = 1e-7f + (float)fabs(x);
            e = 0;
        } else {
            m = 1e-7f + (float)fabs(x / (float)((double (*)(double, double))pow)(10.0, (float)e));
            if (e > 0 && e < 6) {
                dot = e;
                if (e == 5)
                    digits++;
                e = 0;
            }
        }
    }
    n = 0;
    if (x < 0.0f)
        buf[n++] = '-';
    for (i = 0; i < digits; i++) {
        buf[n++] = (int)m + '0';
        if (i == dot)
            buf[n++] = '.';
        m -= (float)(int)m;
        m *= 10.0f;
    }
    if (e != 0) {
        buf[n++] = 'e';
        n += OS_SPrintf(buf + n, data_0210bf00, e);
    } else {
        buf[n] = 0;
    }
    return n;
}

void ScriptVm_FormatInt(s32 p0, s32 p1) {
    OS_SPrintf((void *)p0, (const char *)data_0210bf04, p1);
}

void ScriptVm_FormatUint(s32 p0, s32 p1) {
    OS_SPrintf((void *)p0, (const char *)data_0210bf08, p1);
}

#pragma thumb reset

