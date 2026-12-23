#include <nitro/types.h>
#include "engine/Script/ScriptThread.h"
#include "engine/Script/ScriptVm.h"

#pragma thumb on

s32 ScriptThread_ctor(u8 *p0) {
    ((s32 (*)())ScriptVm_ctor)();
    *(u32 *)p0 = (u32)ScriptThread_vtable;
    *(u32 *)((u8 *)p0 + 0x28) = 0;
    return (s32)p0;
}

static inline UnkFn_02054464 Get_02054464(u16 hi, u16 lo) {
    return kScriptLibraries[hi].tab[lo];
}

void ScriptThread_CallNative(void *self, s32 *msg) {
    s32 v = *msg;
    Get_02054464((v >> 8) & 0xff, v & 0xff)(self, msg);
}

void ScriptThread_unk_02054488(void) {
}

void ScriptThread_CallFunction(u8 *o, s32 a, s32 b, s32 c, s32 e) {
    *(s32 *)(o + 0x28) = e;
    ScriptVm_CallFunction((ScriptVm *)o, a, b, c);
}

void ScriptThread_CallMain(u8 *p0, s32 p1, s32 p2, s32 p3) {
    *(u32 *)((u8 *)p0 + 0x28) = p3;
    ScriptVm_CallMain((ScriptVm *)p0, p1, p2);
}

void ScriptThread_Resume(u8 *p0, s32 p1, s32 p2, s32 p3) {
    *(u32 *)((u8 *)p0 + 0x28) = p3;
    ScriptVm_Resume((ScriptVm *)p0, p1, p2);
}

void ScriptThread_unk_020544b0(void) {
}

void ScriptVm_OnPrint(void) {
}

s32 _ZdlPv();

s32 ScriptThread_deletingDtor(s32 p0) {
    ((s32 (*)())ScriptVm_dtorBase)();
    _ZdlPv(p0);
    return (s32)p0;
}

s32 ScriptThread_dtorMember(s32 p0) {
    ((s32 (*)())ScriptVm_dtorBase)();
    return (s32)p0;
}

void ScriptThread_SetProgram(s32 p0, u8 *p1, s32 p2) {
    ((s32 (*)())ScriptVm_SetProgram)(p0, *(u32 *)((u8 *)p1 + 0x1c), 0);
    *(u8 *)((u8 *)p0 + 0x30) = p2;
}

#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

s32 ScriptThread_Start(ScriptThread *o, s32 a) {
    struct { ScriptThread *o; s32 a; } args;
    ScriptVariant t;
    s32 r;
    args.a = a;
    args.o = o;
    o->waitFrames = 0;
    t.value = 0;
    t.type = 0;
    r = ((s32 (*)(ScriptThread *, ScriptVariant *, s32, void *))ScriptThread_CallMain)(o, &t, 7, &args);
    ScriptVariant_dtor((s32)&t);
    return r;
}

#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

BOOL ScriptThread_Update(ScriptThread *o, s32 a) {
    s32 c = o->waitFrames;
    if (c == 0) {
        struct { ScriptThread *o; s32 a; } args;
        ScriptVariant t;
        args.a = a;
        t.value = 0;
        t.type = 0;
        args.o = o;
        if (((BOOL (*)(ScriptThread *, ScriptVariant *, s32, void *))ScriptThread_Resume)(o, &t, 2, &args)) {
            ScriptVariant_dtor((s32)&t);
            return TRUE;
        }
        o->waitFrames = t.value;
        ScriptVariant_dtor((s32)&t);
    } else if (c != -1) {
        o->waitFrames = c - 1;
    }
    return FALSE;
}

#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void ScriptThread_Stop(void *o, s32 a) {
    struct { void *o; s32 a; } args;
    ScriptVariant t;
    s32 idx;
    args.a = a;
    args.o = o;
    t.value = 0;
    t.type = 0;
    idx = ((s32 (*)(void *, void *))ScriptVm_FindFunction)(o, data_02109024);
    if (idx != -1) {
        ScriptThread_CallFunction(o, (s32)&t, 7, idx, (s32)&args);
    }
    ScriptVm_ClearProgram(o);
    ScriptVariant_dtor((s32)&t);
}

#pragma thumb reset

