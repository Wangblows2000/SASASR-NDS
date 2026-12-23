// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"

typedef struct UnkVal_0206b4d4 UnkVal_0206b4d4;
typedef struct UnkVm_0206b4d4 UnkVm_0206b4d4;

#pragma thumb on

void ScriptVariant_AddRef(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x4) == 5) {
        VMRefString_AddRef((u8 *)(*(u32 *)p0 - 0x2));
        return;
    }
    s32 t0 = ((s32 (*)(...))ScriptTypeHandler_Find)();
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x10))(t0, *(u32 *)p0);
    }
}

void ScriptVariant_Release(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x4) == 5) {
        VMRefString_Release((u8 *)(*(u32 *)p0 - 0x2));
        return;
    }
    s32 t0 = ((s32 (*)(...))ScriptTypeHandler_Find)();
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x14))(t0, *(u32 *)p0);
    }
}

#pragma thumb reset

struct UnkType_func_0206c1e8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(UnkVal_func_0206c1e8 v);
    virtual void v5(UnkVal_func_0206c1e8 v);
};
#pragma thumb on
extern "C" void ScriptValue_AddRef(UnkVal_func_0206c1e8 v, u8 type) {
    if (type == 5) {
        VMRefString_AddRef(v.p - 2);
    } else {
        UnkType_func_0206c1e8 *t = (UnkType_func_0206c1e8 *)ScriptTypeHandler_FindForRef(type);
        if (t != 0) {
            t->v4(v);
        }
    }
}
#pragma thumb reset

struct UnkType_func_0206c21c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(UnkVal_func_0206c21c v);
    virtual void v5(UnkVal_func_0206c21c v);
};
#pragma thumb on
extern "C" void ScriptValue_Release(UnkVal_func_0206c21c v, u8 type) {
    if (type == 5) {
        VMRefString_Release(v.p - 2);
    } else {
        UnkType_func_0206c21c *t = (UnkType_func_0206c21c *)ScriptTypeHandler_FindForRef(type);
        if (t != 0) {
            t->v5(v);
        }
    }
}

void ScriptVm_AssignProgram(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x4c) = (*(u32 *)((u8 *)t0 + 0x4c) - 0x1);
    }
    *(u32 *)((u8 *)p0 + 0x8) = (u32)p1;
    if ((s32)p1 != 0) {
        *(u32 *)((u8 *)p1 + 0x4c) = (*(u32 *)((u8 *)p1 + 0x4c) + 0x1);
    }
}

s32 ScriptOperator_GetInfo(s32 p0) {
    return ((s32)kScriptOperators + ((s32)p0 << 4));
}

#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
s32 ScriptVm_ContinueExecution(ScriptVm *vm, void *out, s32 a) {
    switch (vm->state) {
    case 0:
    case 3:
        ScriptVariant_Assign((u8 *)out, (u8 *)&kScriptNil);
        return 0;
    case 4:
    default:
        return ScriptVm_Execute((UnkVm_0206b4d4 *)vm, (UnkVal_0206b4d4 *)out, a);
    }
}
#pragma thumb reset

typedef void (ScriptVm::*UnkPmf_0206c2a0)(s32, s32);
extern "C" UnkPmf_0206c2a0 data_0210bf74;
#pragma thumb on
extern "C" void ScriptVm_Resume(ScriptVm *o, s32 a, s32 b) {
    UnkPmf_0206c2a0 f = data_0210bf74;
    (o->*f)(a, b);
}
#pragma thumb reset

