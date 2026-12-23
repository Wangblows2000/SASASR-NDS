/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gDisplaySwapped[];
extern u8 gUiSceneManager[];
s32 UiSceneManager_Update();
extern u8 gUiPackageManager[];
s32 UiPackageManager_FinishLoad();
s32 ScriptManager_UpdateAssetLoad();

void ScreenManager_Update(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0xc) != 0) {
        *(u32 *)((u8 *)p0 + 0x8) = *(u32 *)((u8 *)p0 + (*(u32 *)((u8 *)p0 + 0x10) << 2));
    }
    if (*(u8 *)gDisplaySwapped != 0) {
        UiSceneManager_Update(gUiSceneManager);
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        if (*(u8 *)((u8 *)p0 + 0xc) != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
            *(u8 *)((u8 *)p0 + 0xc) = 0;
        }
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x8) + 0xc))(*(u32 *)((u8 *)p0 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x8) + 0xc));
    }
    UiPackageManager_FinishLoad(gUiPackageManager, *(u32 *)((u8 *)p0 + 0x18));
    ScriptManager_UpdateAssetLoad();
}

#pragma thumb reset
