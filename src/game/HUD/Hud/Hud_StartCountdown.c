// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02007214 {
    u8 unk0[0x11c];
    u16 unk11C;
} UnkStruct_02007214;

extern u8 gUiSceneManager[];
void UiSceneManager_PlayAnim(void *a, u32 b, u32 c, u32 d, u32 e, u32 f);

void Hud_StartCountdown(UnkStruct_02007214 *self) {
    UiSceneManager_PlayAnim(gUiSceneManager, 0x5470613e, 0x3e3460a8, 0x86b47265, 0, 1);
    self->unk11C = 0;
}

#pragma thumb reset
