/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_PlayAnim();

void MissionEndMessages_ShowFinish(void) {
    UiSceneManager_PlayAnim(gUiSceneManager, 0xbc254e16, 0x60b1fef3, 0x48ad07d4, 0, 1);
}

#pragma thumb reset
