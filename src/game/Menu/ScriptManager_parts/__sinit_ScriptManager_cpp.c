#include <nitro/types.h>
#include "game/Menu/ScriptManager.h"
#include "libs/Runtime/cplus/exception_support.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_ScriptManager_cpp(void)
{
    ((u32 *)&sScriptManager)[1] = -1;
    ((u32 *)&sScriptManager)[4] = -1;
    ((u32 *)&sScriptManager)[6] = 0;
    __cxa_vec_ctor(sScriptSlots, 6, 0x48, ((void (*)(void *))ScriptSlot_ctor), ((void (*)(void *))ScriptSlot_dtor));
    __register_global_object(0, (s32)((void (*)(void *))ScriptManager_DestroySlots), sScriptSlotsDtorNode);
    (*(UnkStruct_020ebb84 *)sPostedMessages).f10 = 0;
    (*(UnkStruct_020ebb84 *)sPostedMessages).f14 = 0;
    data_02118508.f10 = 0;
    data_02118508.f14 = 0;
    data_02118520.f10 = 0;
    data_02118520.f14 = 0;
    data_02118538.f10 = 0;
    data_02118538.f14 = 0;
    data_02118550.f10 = 0;
    data_02118550.f14 = 0;
    data_02118568.f10 = 0;
    data_02118568.f14 = 0;
    data_02118580.f10 = 0;
    data_02118580.f14 = 0;
    data_02118598.f10 = 0;
    data_02118598.f14 = 0;
    data_021185b0.f10 = 0;
    data_021185b0.f14 = 0;
    data_021185c8.f10 = 0;
    data_021185c8.f14 = 0;
    data_021185e0.f10 = 0;
    data_021185e0.f14 = 0;
    data_021185f8.f10 = 0;
    data_021185f8.f14 = 0;
    data_02118610.f10 = 0;
    data_02118610.f14 = 0;
    data_02118628.f10 = 0;
    data_02118628.f14 = 0;
    data_02118640.f10 = 0;
    data_02118640.f14 = 0;
    data_02118658.f10 = 0;
    data_02118658.f14 = 0;
    __register_global_object(0, (s32)((void (*)(void *))ScriptManager_DestroyPostedMessages), sPostedMessagesDtorNode);
    (*(UnkStruct_020ebb84 *)sMessages).f10 = 0;
    (*(UnkStruct_020ebb84 *)sMessages).f14 = 0;
    data_02118688.f10 = 0;
    data_02118688.f14 = 0;
    data_021186a0.f10 = 0;
    data_021186a0.f14 = 0;
    data_021186b8.f10 = 0;
    data_021186b8.f14 = 0;
    data_021186d0.f10 = 0;
    data_021186d0.f14 = 0;
    data_021186e8.f10 = 0;
    data_021186e8.f14 = 0;
    data_02118700.f10 = 0;
    data_02118700.f14 = 0;
    data_02118718.f10 = 0;
    data_02118718.f14 = 0;
    data_02118730.f10 = 0;
    data_02118730.f14 = 0;
    data_02118748.f10 = 0;
    data_02118748.f14 = 0;
    data_02118760.f10 = 0;
    data_02118760.f14 = 0;
    data_02118778.f10 = 0;
    data_02118778.f14 = 0;
    data_02118790.f10 = 0;
    data_02118790.f14 = 0;
    data_021187a8.f10 = 0;
    data_021187a8.f14 = 0;
    data_021187c0.f10 = 0;
    data_021187c0.f14 = 0;
    data_021187d8.f10 = 0;
    data_021187d8.f14 = 0;
    __register_global_object(0, (s32)((void (*)(void *))ScriptManager_DestroyMessages), sMessagesDtorNode);
}
#pragma thumb reset
#pragma section init end
