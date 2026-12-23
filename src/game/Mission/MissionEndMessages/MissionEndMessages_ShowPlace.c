// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u32 kMissionPlaceTextures[];
extern u8 gUiSceneManager[];

void UiSceneManager_SwapTexture(void *mgr, u32 id, u32 v, s32 n);
void UiSceneManager_SetTexture(void *mgr, u32 id, u32 v);
void UiSceneManager_PlayAnim(void *mgr, u32 id, u32 a, u32 b, s32 c, s32 d);

void MissionEndMessages_ShowPlace(void *self, s32 n) {
    s32 idx = n - 1;
    UiSceneManager_SwapTexture(gUiSceneManager, 0x8d273a4a, kMissionPlaceTextures[idx], 1);
    UiSceneManager_SetTexture(gUiSceneManager, 0x8d273a4a, kMissionPlaceTextures[idx]);
    UiSceneManager_PlayAnim(gUiSceneManager, 0x91081d04, 0x60b1fef3, 0x797fa9cc, 0, 1);
}

#pragma thumb reset
