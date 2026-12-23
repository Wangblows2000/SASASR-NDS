#include <nitro/types.h>

typedef struct {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x30 - 8];
    u8 f30;
} UnkStruct_02009c1c;

extern const u32 kRacerWarningIcons[];
extern const u32 kProjectileWarningIcons[];
extern u8 gUiSceneManager[];
void UiSceneManager_SetAnimProgress(void *a, u32 b, u32 c, u32 d, s32 e);

#pragma thumb on
void HudRearWarnings_Reset(UnkStruct_02009c1c *s) {
    u8 i;
    u8 j;
    s->f7 = 0;
    s->f30 = 0;
    for (i = 0; i < 5; i++) {
        u32 h = kRacerWarningIcons[i];
        UiSceneManager_SetAnimProgress(gUiSceneManager, h, 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    for (j = 0; j < 4; j++) {
        u32 h = kProjectileWarningIcons[j];
        UiSceneManager_SetAnimProgress(gUiSceneManager, h, 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
}
#pragma thumb reset
