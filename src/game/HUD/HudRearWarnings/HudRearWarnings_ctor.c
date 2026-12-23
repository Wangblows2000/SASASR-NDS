#include <nitro/types.h>

typedef struct {
    u32 a;
    u32 b;
} UnkPair_02009b30;

typedef struct {
    void *vt;
    u8 pad4[3];
    u8 f7;
    UnkPair_02009b30 arr1[5];
    u32 pad30;
    UnkPair_02009b30 arr2[4];
} UnkStruct_02009b30;

extern u8 HudRearWarnings_vtable[];
extern const u32 kRacerWarningIcons[];
extern const u32 kProjectileWarningIcons[];
extern u8 gUiSceneManager[];
void UiSceneManager_SetAnimProgress(void *a, u32 b, u32 c, u32 d, s32 e);
void UiSceneManager_HideObject(void *a, u32 b, s32 c);

#pragma thumb on
UnkStruct_02009b30 *HudRearWarnings_ctor(UnkStruct_02009b30 *s) {
    u8 i;
    u8 j;
    s->vt = HudRearWarnings_vtable;
    s->f7 = 0;
    for (i = 0; i < 5; i++) {
        s->arr1[i].a = 0;
        s->arr1[i].b = 0;
        UiSceneManager_SetAnimProgress(gUiSceneManager, kRacerWarningIcons[i], 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    for (j = 0; j < 4; j++) {
        s->arr2[j].a = 0;
        s->arr2[j].b = 0;
        UiSceneManager_SetAnimProgress(gUiSceneManager, kProjectileWarningIcons[j], 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    UiSceneManager_HideObject(gUiSceneManager, 0x2171f9fc, 1);
    return s;
}
#pragma thumb reset
