#include <nitro/types.h>
#include "game/Menu/FrontEndScreen.h"
#include "engine/Memory/Heap.h"
#include "game/Menu/FrontEnd.h"
#include "game/Menu/FrontEndScene.h"
#include "game/Menu/Screen.h"
#include "game/Menu/ScriptManager.h"
#include "game/Menu/ScriptNetwork.h"

#pragma thumb on

s32 FrontEndScreen_ctor(u8 *p0) {
    Screen_ctor(p0);
    *(u32 *)p0 = (u32)FrontEndScreen_vtable;
    return (s32)p0;
}

s32 FrontEndScreen_dtor(s32 p0) {
    Screen_dtorBase();
    return (s32)p0;
}

s32 _ZdlPv();

s32 FrontEndScreen_deletingDtor(s32 p0) {
    Screen_dtorBase();
    _ZdlPv(p0);
    return (s32)p0;
}

s32 _Znwm();

void FrontEndScreen_Enter(void) {
    ScriptManager_Init();
    ScriptManager_LoadPackage(data_02108404, data_02108424);
    s32 t0 = _Znwm(0x200);
    s32 v1 = t0;
    if (t0 != 0) {
        s32 t2 = (s32)FrontEndScene_ctor((UnkStruct_02048f14 *)t0);
        v1 = t2;
    }
    *(u32 *)((u8 *)&gFrontEndScene) = v1;
    ScriptManager_Start((s32)data_02108430, 1);
}

void FrontEndScreen_Update(void) {
    FrontEnd_UpdateNetwork((void *)*(u32 *)((u8 *)&gFrontEnd));
    FrontEnd_DeliverEvents((FrontEnd *)*(u32 *)((u8 *)&gFrontEnd));
    FrontEnd_SetClearEvents(*(u32 *)((u8 *)&gFrontEnd), 1);
    ScriptManager_Update();
    s32 t0 = FrontEnd_ShouldClearEvents(*(u32 *)((u8 *)&gFrontEnd));
    if (t0 != 0) {
        FrontEnd_ClearEvents((FrontEnd *)*(u32 *)((u8 *)&gFrontEnd));
    }
    FrontEndScene_Update((UnkStruct_sndset_FrontEndScene_Update *)*(u32 *)((u8 *)&gFrontEndScene));
}

void FrontEndScreen_Draw(void) {
    FrontEndScene_Draw((UnkStruct_02049398 *)*(u32 *)((u8 *)&gFrontEndScene));
}

void FrontEndScreen_Exit(void) {
    FrontEndScene_Clear((UnkStruct_02049068 *)*(u32 *)((u8 *)&gFrontEndScene));
    ScriptManager_Unload();
    ScriptManager_UnloadAssets(3);
    ScriptManager_Shutdown();
    s32 t0 = *(u32 *)((u8 *)&gFrontEndScene);
    if (t0 != 0) {
        FrontEndScene_dtor((UnkStruct_02049010 *)t0);
        _ZdlPv(t0);
    }
    Heap_Reset(1);
}

#pragma thumb reset

