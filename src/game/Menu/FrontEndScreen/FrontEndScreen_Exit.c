/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gFrontEndScene[];
s32 FrontEndScene_Clear();
s32 ScriptManager_Unload();
s32 ScriptManager_UnloadAssets();
s32 ScriptManager_Shutdown();
s32 FrontEndScene_dtor();
s32 _ZdlPv();
s32 Heap_Reset();

void FrontEndScreen_Exit(void) {
    FrontEndScene_Clear(*(u32 *)gFrontEndScene);
    ScriptManager_Unload();
    ScriptManager_UnloadAssets(3);
    ScriptManager_Shutdown();
    s32 t0 = *(u32 *)gFrontEndScene;
    if (t0 != 0) {
        FrontEndScene_dtor(t0);
        _ZdlPv(t0);
    }
    Heap_Reset(1);
}

#pragma thumb reset
