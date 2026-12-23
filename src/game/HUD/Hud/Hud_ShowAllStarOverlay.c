// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020074fc {
    u8 unk0[0x11d];
    u8 unk11D;
} UnkStruct_020074fc;

extern UnkStruct_020074fc *gGameData;
extern u8 gUiSceneManager[];
void UiSceneManager_PlayLoopingAnim(void *a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 g, u32 h);
void UiSceneManager_JumpToLabel(void *a, u32 b, u32 c, u32 d);

void Hud_ShowAllStarOverlay(void) {
    if (gGameData->unk11D == 2) {
        UiSceneManager_PlayLoopingAnim(gUiSceneManager, 0xcbcd81d2, 0xdf46ac5d, 0xdf46ac5d, 0x7f6230ee, 0, -1, 1);
        UiSceneManager_JumpToLabel(gUiSceneManager, 0x89d577e9, 0x5e391a57, 1);
    } else {
        UiSceneManager_PlayLoopingAnim(gUiSceneManager, 0x89d577e9, 0xdf46ac5d, 0xdf46ac5d, 0x7f6230ee, 0, -1, 1);
        UiSceneManager_JumpToLabel(gUiSceneManager, 0xcbcd81d2, 0x5e391a57, 1);
    }
}

#pragma thumb reset
