/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sScriptAsset[];
extern u8 gUiPackageManager[];
s32 UiPackageManager_FinishLoad();

void ScriptManager_UpdateAssetLoad(void) {
    if (*(u32 *)((u8 *)sScriptAsset + 0x4) == 1) {
        s32 t0 = UiPackageManager_FinishLoad(gUiPackageManager, *(u32 *)((u8 *)sScriptAsset + 0xc));
        if (t0 != 0) {
            *(u32 *)((u8 *)sScriptAsset + 0x4) = 2;
        }
    }
}

#pragma thumb reset
