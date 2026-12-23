// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"
#include "libs/MSL/common/strtold.h"
#include "libs/MSL/common/strtoul.h"

extern "C" void _ZdlPv(void *p);

#pragma thumb on

s32 ScriptTypeHandler_ctor(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)p0 = (u32)ScriptTypeHandler_vtable;
    s32 t0 = ScriptTypeHandler_Register((s32)p0, p2);
    *(u32 *)((u8 *)p0 + 0x4) = t0;
    *(u8 *)((u8 *)p0 + 0x8) = 1;
    *(u32 *)((u8 *)p0 + 0xc) = p1;
    return (s32)p0;
}

void ScriptTypeHandler_dtor(void) {
}

s32 ScriptTypeHandler_deletingDtor(s32 p0) {
    _ZdlPv((void *)p0);
    return (s32)p0;
}

void ScriptTypeHandler_dtorBase(void) {
}

s32 ScriptTypeHandler_GetName(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0xc);
}

s32 ScriptTypeHandler_unk_02069a68(void) {
    return 0;
}

s32 ScriptTypeHandler_unk_02069a6c(void) {
    return 0;
}

void ScriptTypeHandler_AddRef(void) {
}

void ScriptTypeHandler_Release(void) {
}

void ScriptTypeHandler_Print(s32 p0, s32 p1) {
    ScriptVm_Print((u8 *)p1, (s32)data_0210bef0);
}

s32 ScriptTypeHandler_Convert(void) {
    return 0;
}

BOOL ScriptTypeHandler_BinaryOp(void *a0, void *a1, s32 msg, UnkStruct_func_02069a8c *a, UnkStruct_func_02069a8c *b, void *c) {
    if (msg == 0x14) {
        if (a->f4 == b->f4) {
            return FALSE;
        }
        ScriptVariant_SetInt((u8 *)c, 0);
        return TRUE;
    }
    if (msg == 0x15) {
        if (a->f4 == b->f4) {
            return FALSE;
        }
        ScriptVariant_SetInt((u8 *)c, 1);
        return TRUE;
    }
    return FALSE;
}

BOOL ScriptTypeHandler_BinaryOpRight(void *a0, void *a1, s32 msg, UnkStruct_func_02069acc *a, UnkStruct_func_02069acc *b, void *c) {
    if (msg == 0x14) {
        if (a->f4 == b->f4) {
            return FALSE;
        }
        ScriptVariant_SetInt((u8 *)c, 0);
        return TRUE;
    }
    if (msg == 0x15) {
        if (a->f4 == b->f4) {
            return FALSE;
        }
        ScriptVariant_SetInt((u8 *)c, 1);
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on

extern "C" BOOL ScriptTypeHandler_UnaryOp(void *a, void *b, s32 type, void *d, void *out) {
    if (type == 7) {
        ((void (*)(void *, s32))ScriptVariant_SetInt)(out, 0);
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 ScriptTypeHandler_ToBool(void) {
    return 1;
}

s32 ScriptTypeHandler_GetCount(void) {
    return 0;
}

s32 ScriptTypeHandler_GetKeys(void) {
    return 0;
}

s32 ScriptTypeHandler_IterBegin(void) {
    return 0;
}

void ScriptTypeHandler_IterNext(void) {
}

s32 ScriptTypeHandler_IterGet(void) {
    return 0;
}

s32 ScriptTypeHandler_unk_02069b3c(void) {
    return 0;
}

s32 ScriptTypeHandler_unk_02069b40(void) {
    return 0;
}

void ScriptTypeHandler_unk_02069b44(void) {
}

s32 ScriptTypeHandler_unk_02069b48(void) {
    return 0;
}

s32 ScriptTypeHandler_GetElement(void) {
    return 0;
}

s32 ScriptTypeHandler_SetElement(void) {
    return 0;
}

s32 ScriptTypeHandler_RemoveElement(void) {
    return 0;
}

void ScriptTypeHandler_Relocate(void) {
}

s32 ScriptTypeHandler_Create(void) {
    return 0;
}

void ScriptTypeHandler_SetTypeId(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x4) = p1;
}

s32 ScriptTypeHandler_Register(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)sScriptTypeHandlers + ((s32)p1 << 2));
    if (t0 != 0) {
        s32 t1 = *(u32 *)sNextScriptTypeId;
        s32 t2 = (*(u32 *)sNextScriptTypeId << 2);
        *(u32 *)((u8 *)sScriptTypeHandlers + t2) = t0;
        ScriptTypeHandler_SetTypeId((u8 *)t0, t1);
        *(u32 *)sNextScriptTypeId = (*(u32 *)sNextScriptTypeId + 0x1);
    }
    *(u32 *)((u8 *)sScriptTypeHandlers + ((s32)p1 << 2)) = p0;
    return (s32)p1;
}

s32 ScriptTypeHandler_FindForRef(s32 p0) {
    return *(u32 *)((u8 *)sScriptTypeHandlers + ((s32)p0 << 2));
}

s32 ScriptTypeHandler_Find(s32 p0) {
    return *(u32 *)((u8 *)sScriptTypeHandlers + ((s32)p0 << 2));
}

#pragma thumb reset

struct UnkHandler_02069bb0 {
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
extern "C" float ScriptVm_PopFloat(ScriptVm *vm) {
    u32 i;
    vm->top--;
    i = vm->top;
    switch (vm->types[i]) {
    case 0:
        return 0.0f;
    case 1:
        return *(float *)&vm->values[i];
    case 2:
        return (float)(s32)vm->values[i];
    case 3:
        return (float)vm->values[i];
    case 4:
        return (float)vm->values[i];
    case 5: {
        float f = (float)((double (*)(const char *))atof)((const char *)vm->values[i]);
        VMRefString_Release((u8 *)(vm->values[vm->top] - 2));
        return f;
    }
    case 6:
        return (float)((double (*)(const char *))atof)((const char *)vm->values[i]);
    default: {
        UnkHandler_02069bb0 *h = (UnkHandler_02069bb0 *)ScriptTypeHandler_Find(vm->types[i]);
        ScriptVariant v;
        float r;
        v.value = 0;
        v.type = 0;
        if (!h->Convert(vm->values[vm->top], 1, &v)) {
            v.value = 0;
        }
        h->Release(vm->values[vm->top]);
        r = *(float *)&v.value;
        ScriptVariant_dtor((s32)&v);
        return r;
    }
    }
}
#pragma thumb reset

struct UnkHandler_02069c94 {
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
extern "C" s32 ScriptVm_PopInt(ScriptVm *vm) {
    u32 i;
    vm->top--;
    i = vm->top;
    switch (vm->types[i]) {
    case 0:
        return 0;
    case 1:
        return (s32)*(float *)&vm->values[i];
    case 2:
        return vm->values[i];
    case 3:
        return vm->values[i];
    case 4:
        return vm->values[i];
    case 5: {
        s32 n = ((s32 (*)(const char *))atoi)((const char *)vm->values[i]);
        VMRefString_Release((u8 *)(vm->values[vm->top] - 2));
        return n;
    }
    case 6:
        return ((s32 (*)(const char *))atoi)((const char *)vm->values[i]);
    default: {
        UnkHandler_02069c94 *h = (UnkHandler_02069c94 *)ScriptTypeHandler_Find(vm->types[i]);
        ScriptVariant v;
        s32 r;
        v.value = 0;
        v.type = 0;
        if (!h->Convert(vm->values[vm->top], 2, &v)) {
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

