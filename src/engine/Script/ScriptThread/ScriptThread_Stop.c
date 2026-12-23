#include <nitro/types.h>
#include "w15/var.h"

#pragma thumb on

extern u8 data_02109024[];
s32 ScriptVm_FindFunction(void *o, void *name);
void ScriptThread_CallFunction(void *o, UnkVar_w15 *t, s32 id, s32 idx, void *args);
void ScriptVm_ClearProgram(void *o);

void ScriptThread_Stop(void *o, s32 a) {
    struct { void *o; s32 a; } args;
    UnkVar_w15 t;
    s32 idx;
    args.a = a;
    args.o = o;
    t.a = 0;
    t.b = 0;
    idx = ScriptVm_FindFunction(o, data_02109024);
    if (idx != -1) {
        ScriptThread_CallFunction(o, &t, 7, idx, &args);
    }
    ScriptVm_ClearProgram(o);
    ScriptVariant_dtor(&t);
}

#pragma thumb reset
