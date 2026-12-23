// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"
#include "engine/Core/Lookup2Hash.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"

typedef struct UnkCode_0206c460 UnkCode_0206c460;
typedef struct UnkEnt_0206c3e4 UnkEnt_0206c3e4;

struct UnkEnt_0206c3e4 {
    u32 pad0;
    u32 key;
    s32 val;
};

struct UnkCode_0206c460 {
    u8 pad0[0x20];
    s32 f20;
};

typedef s32 (ScriptVm::*UnkPmf_0206c358)(s32, s32);
extern "C" UnkPmf_0206c358 data_0210bf84;
#pragma thumb on
extern "C" s32 ScriptVm_CallFunction(ScriptVm *vm, s32 a, s32 b, s32 off) {
    u16 sp;
    UnkPmf_0206c358 f;
    u32 c;
    if (off == -1) {
        return 1;
    }
    sp = vm->top;
    ScriptVm_PushInt((u8 *)vm, 0);
    ScriptVm_PushInt((u8 *)vm, 0);
    ScriptVm_PushInt((u8 *)vm, vm->state);
    if (vm->state != 0) {
        ScriptVm_PushInt((u8 *)vm, (s32)(vm->ip - ((u32)vm->program + vm->program->codeOffset)));
        ScriptVm_PushInt((u8 *)vm, vm->frameBase);
    }
    vm->state = 4;
    c = (u32)vm->program + off;
    vm->frameBase = sp;
    ScriptIp_Set((u8 *)&vm->ip, c + vm->program->codeOffset);
    f = data_0210bf84;
    return (vm->*f)(a, b);
}

s32 ScriptProgram_FindFunction(u32 key, UnkObj_0206c3e4 *o, void *unused) {
    u8 *t;
    s32 lo;
    s32 hi;
    s32 mid;
    UnkEnt_0206c3e4 *e;
    if (o == NULL) {
        return -1;
    }
    t = (u8 *)o + o->f14;
    lo = 0;
    hi = *(u32 *)t;
    for (;;) {
        mid = lo + (hi - lo) / 2;
        e = (UnkEnt_0206c3e4 *)(t + mid * 8);
        if (key == e->key) {
            return e->val;
        }
        if (mid == lo) {
            break;
        }
        if (e->key > key) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    return -1;
}

void ScriptVm_FindFunctionByKey(u8 *p0, s32 p1) {
    ScriptProgram_FindFunction(p1, (UnkObj_0206c3e4 *)*(u32 *)((u8 *)p0 + 0x8), p0);
}

void ScriptVm_FindFunction(s32 p0, s32 p1) {
    s32 t0 = strlen((const char *)p1);
    s32 t1 = Hash_Lookup2((const u8 *)p1, t0, 0x4c11db7);
    ScriptVm_FindFunctionByKey((u8 *)p0, t1);
}

#pragma thumb reset

struct UnkVm_0206c460 {
    virtual void v0();
    virtual void v1();
    virtual void *Alloc(u32 size, const void *tag);
    virtual void Free(void *p);
    u32 f4;
    UnkCode_0206c460 *f8;
    u32 *fc;
    u8 *f10;
    u16 cap;
    u16 sp;
};
extern "C" u8 data_0210bf8c[];
extern "C" u8 data_0210bf94[];
#pragma thumb on
extern "C" void ScriptVm_GrowStack(UnkVm_0206c460 *vm) {
    void *p;
    if (vm->sp + 1 < vm->cap) {
        return;
    }
    if (vm->f8 != NULL) {
        vm->cap += vm->f8->f20;
    } else {
        vm->cap += 0x20;
    }
    p = vm->Alloc(vm->cap * 4, data_0210bf8c);
    if (vm->fc != NULL) {
        memcpy(p, vm->fc, vm->sp * 4);
        vm->Free(vm->fc);
    }
    vm->fc = (u32 *)p;
    p = vm->Alloc(vm->cap, data_0210bf94);
    if (vm->f10 != NULL) {
        memcpy(p, vm->f10, vm->sp);
        vm->Free(vm->f10);
    }
    vm->f10 = (u8 *)p;
}

void ScriptVm_PushFloat(u8 *p0, s32 p1) {
    ((s32 (*)(...))ScriptVm_GrowStack)();
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + (*(u16 *)((u8 *)p0 + 0x16) << 2)) = p1;
    *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x10) + *(u16 *)((u8 *)p0 + 0x16)) = 1;
    *(u16 *)((u8 *)p0 + 0x16) = (*(u16 *)((u8 *)p0 + 0x16) + 0x1);
}

void ScriptVm_PushInt(u8 *p0, s32 p1) {
    ((s32 (*)(...))ScriptVm_GrowStack)();
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + (*(u16 *)((u8 *)p0 + 0x16) << 2)) = p1;
    *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x10) + *(u16 *)((u8 *)p0 + 0x16)) = 2;
    *(u16 *)((u8 *)p0 + 0x16) = (*(u16 *)((u8 *)p0 + 0x16) + 0x1);
}

void ScriptVm_PushUint(u8 *p0, s32 p1) {
    ((s32 (*)(...))ScriptVm_GrowStack)();
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + (*(u16 *)((u8 *)p0 + 0x16) << 2)) = p1;
    *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x10) + *(u16 *)((u8 *)p0 + 0x16)) = 3;
    *(u16 *)((u8 *)p0 + 0x16) = (*(u16 *)((u8 *)p0 + 0x16) + 0x1);
}

void ScriptVm_PushConstString(u8 *p0, s32 p1) {
    ((s32 (*)(...))ScriptVm_GrowStack)();
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + (*(u16 *)((u8 *)p0 + 0x16) << 2)) = p1;
    *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x10) + *(u16 *)((u8 *)p0 + 0x16)) = 6;
    *(u16 *)((u8 *)p0 + 0x16) = (*(u16 *)((u8 *)p0 + 0x16) + 0x1);
}

void ScriptVm_PushRefString(u8 *p0, s32 p1) {
    ((s32 (*)(...))ScriptVm_GrowStack)();
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + (*(u16 *)((u8 *)p0 + 0x16) << 2)) = (u32)((u8 *)p1 + 0x2);
    *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x10) + *(u16 *)((u8 *)p0 + 0x16)) = 5;
    ((s32 (*)(...))ScriptValue_AddRef)(*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + (*(u16 *)((u8 *)p0 + 0x16) << 2)), *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x10) + *(u16 *)((u8 *)p0 + 0x16)), *(u16 *)((u8 *)p0 + 0x16));
    *(u16 *)((u8 *)p0 + 0x16) = (*(u16 *)((u8 *)p0 + 0x16) + 0x1);
}

#pragma thumb reset

