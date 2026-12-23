#include <nitro/types.h>

typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; } UnkStruct_020ebb84;

extern u32 sScriptManager[];
extern u8 sScriptSlots[];
extern u8 sScriptSlotsDtorNode[];
extern u8 sPostedMessagesDtorNode[];
extern u8 sMessagesDtorNode[];
extern UnkStruct_020ebb84 sPostedMessages;
extern UnkStruct_020ebb84 data_02118508;
extern UnkStruct_020ebb84 data_02118520;
extern UnkStruct_020ebb84 data_02118538;
extern UnkStruct_020ebb84 data_02118550;
extern UnkStruct_020ebb84 data_02118568;
extern UnkStruct_020ebb84 data_02118580;
extern UnkStruct_020ebb84 data_02118598;
extern UnkStruct_020ebb84 data_021185b0;
extern UnkStruct_020ebb84 data_021185c8;
extern UnkStruct_020ebb84 data_021185e0;
extern UnkStruct_020ebb84 data_021185f8;
extern UnkStruct_020ebb84 data_02118610;
extern UnkStruct_020ebb84 data_02118628;
extern UnkStruct_020ebb84 data_02118640;
extern UnkStruct_020ebb84 data_02118658;
extern UnkStruct_020ebb84 sMessages;
extern UnkStruct_020ebb84 data_02118688;
extern UnkStruct_020ebb84 data_021186a0;
extern UnkStruct_020ebb84 data_021186b8;
extern UnkStruct_020ebb84 data_021186d0;
extern UnkStruct_020ebb84 data_021186e8;
extern UnkStruct_020ebb84 data_02118700;
extern UnkStruct_020ebb84 data_02118718;
extern UnkStruct_020ebb84 data_02118730;
extern UnkStruct_020ebb84 data_02118748;
extern UnkStruct_020ebb84 data_02118760;
extern UnkStruct_020ebb84 data_02118778;
extern UnkStruct_020ebb84 data_02118790;
extern UnkStruct_020ebb84 data_021187a8;
extern UnkStruct_020ebb84 data_021187c0;
extern UnkStruct_020ebb84 data_021187d8;

void ScriptSlot_ctor(void *);
void ScriptSlot_dtor(void *);
void ScriptManager_DestroySlots(void *);
void ScriptManager_DestroyPostedMessages(void *);
void ScriptManager_DestroyMessages(void *);
void __cxa_vec_ctor(void *p, u32 n, u32 size, void (*ctor)(void *), void (*dtor)(void *));
void __register_global_object(void *obj, void (*dtor)(void *), void *chain);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_ScriptManager_cpp(void)
{
    sScriptManager[1] = -1;
    sScriptManager[4] = -1;
    sScriptManager[6] = 0;
    __cxa_vec_ctor(sScriptSlots, 6, 0x48, ScriptSlot_ctor, ScriptSlot_dtor);
    __register_global_object(0, ScriptManager_DestroySlots, sScriptSlotsDtorNode);
    sPostedMessages.f10 = 0;
    sPostedMessages.f14 = 0;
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
    __register_global_object(0, ScriptManager_DestroyPostedMessages, sPostedMessagesDtorNode);
    sMessages.f10 = 0;
    sMessages.f14 = 0;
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
    __register_global_object(0, ScriptManager_DestroyMessages, sMessagesDtorNode);
}
#pragma thumb reset
#pragma section init end
