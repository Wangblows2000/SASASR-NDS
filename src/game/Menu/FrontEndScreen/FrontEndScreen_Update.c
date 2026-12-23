/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gFrontEnd[];
s32 FrontEnd_UpdateNetwork();
s32 FrontEnd_DeliverEvents();
s32 FrontEnd_SetClearEvents();
s32 ScriptManager_Update();
s32 FrontEnd_ShouldClearEvents();
s32 FrontEnd_ClearEvents();
extern u8 gFrontEndScene[];
s32 FrontEndScene_Update();

void FrontEndScreen_Update(void) {
    FrontEnd_UpdateNetwork(*(u32 *)gFrontEnd);
    FrontEnd_DeliverEvents(*(u32 *)gFrontEnd);
    FrontEnd_SetClearEvents(*(u32 *)gFrontEnd, 1);
    ScriptManager_Update();
    s32 t0 = FrontEnd_ShouldClearEvents(*(u32 *)gFrontEnd);
    if (t0 != 0) {
        FrontEnd_ClearEvents(*(u32 *)gFrontEnd);
    }
    FrontEndScene_Update(*(u32 *)gFrontEndScene);
}

#pragma thumb reset
