#include <nitro/types.h>

typedef struct {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x30 - 8];
    u8 f30;
} UnkStruct_02009bb0;

extern const u32 kRacerWarningIcons[];
extern const u32 kProjectileWarningIcons[];
extern u8 gUiSceneManager[];
void UiSceneManager_SetAnimProgress(void *a, u32 b, u32 c, u32 d, s32 e);
void UiSceneManager_ShowObject(void *a, u32 b, s32 c);

#pragma thumb on
void HudRearWarnings_ResetAndShow(UnkStruct_02009bb0 *s) {
    u8 i;
    s->f7 = 0;
    s->f30 = 0;
    for (i = 0; i < 5; i++) {
        UiSceneManager_SetAnimProgress(gUiSceneManager, kRacerWarningIcons[i], 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    for (i = 0; i < 4; i++) {
        UiSceneManager_SetAnimProgress(gUiSceneManager, kProjectileWarningIcons[i], 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    UiSceneManager_ShowObject(gUiSceneManager, 0x2171f9fc, 1);
}
#pragma thumb reset
