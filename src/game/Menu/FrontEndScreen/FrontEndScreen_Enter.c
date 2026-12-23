/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptManager_Init();
extern u8 data_02108404[];
extern u8 data_02108424[];
s32 ScriptManager_LoadPackage();
s32 _Znwm();
s32 FrontEndScene_ctor();
extern u8 gFrontEndScene[];
extern u8 data_02108430[];
s32 ScriptManager_Start();

void FrontEndScreen_Enter(void) {
    ScriptManager_Init();
    ScriptManager_LoadPackage(data_02108404, data_02108424);
    s32 t0 = _Znwm(0x200);
    s32 v1 = t0;
    if (t0 != 0) {
        s32 t2 = FrontEndScene_ctor();
        v1 = t2;
    }
    *(u32 *)gFrontEndScene = v1;
    ScriptManager_Start(data_02108430, 1);
}

#pragma thumb reset
