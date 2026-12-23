#include <nitro/types.h>

extern s32 sScriptGlobals;
extern s32 sNextScriptTypeId[];
extern u8 kScriptNil[];
extern u8 sScriptNilDtorNode[];
extern u8 gScriptArrayType[];
extern u8 sScriptMapType[];
void ScriptValue_AddRef(s32 a, s32 b);
void ScriptVariant_dtor(void *self);
void ScriptArrayType_ctor(void *self);
void ScriptMapType_ctor(void *self);
void __register_global_object(void *obj, void (*dtor)(void *), void *node);

#pragma opt_propagation off

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_ScriptVm_cpp(void)
{
    void *obj;

    sScriptGlobals = 0;
    obj = kScriptNil;
    sNextScriptTypeId[2] = 0;
    sNextScriptTypeId[1] = 0;
    ScriptValue_AddRef(0, 0);
    __register_global_object(obj, ScriptVariant_dtor, sScriptNilDtorNode);
    ScriptArrayType_ctor(gScriptArrayType);
    ScriptMapType_ctor(sScriptMapType);
}
#pragma thumb reset
#pragma section init end
