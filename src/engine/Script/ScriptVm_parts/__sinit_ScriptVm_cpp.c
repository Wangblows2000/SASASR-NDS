#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"
#include "libs/Runtime/cplus/exception_support.h"

#pragma opt_propagation off

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_ScriptVm_cpp(void)
{
    void *obj;

    (*(s32 *)sScriptGlobals) = 0;
    obj = ((u8 *)&kScriptNil);
    ((s32 *)sNextScriptTypeId)[2] = 0;
    ((s32 *)sNextScriptTypeId)[1] = 0;
    ScriptValue_AddRef(*(UnkVal_func_0206c1e8 *)&((s32 *)sNextScriptTypeId)[1], 0);
    __register_global_object((s32)obj, (s32)((void (*)(void *))ScriptVariant_dtor), sScriptNilDtorNode);
    ScriptArrayType_ctor(((u8 *)&gScriptArrayType));
    ScriptMapType_ctor(((u8 *)&sScriptMapType));
}
#pragma thumb reset
#pragma section init end
