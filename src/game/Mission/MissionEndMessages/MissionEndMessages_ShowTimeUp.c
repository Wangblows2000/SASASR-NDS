// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];

void UiSceneManager_SwapTexture(void *mgr, u32 id, u32 v, s32 n);
void UiSceneManager_PlayAnim(void *mgr, u32 id, u32 a, u32 b, s32 c, s32 d);

void MissionEndMessages_ShowTimeUp(void) {
    UiSceneManager_SwapTexture(gUiSceneManager, 0xec7fda0b, 0xd3005e50, 1);
    UiSceneManager_PlayAnim(gUiSceneManager, 0xbc254e16, 0x60b1fef3, 0x48ad07d4, 0, 1);
}

#pragma thumb reset
