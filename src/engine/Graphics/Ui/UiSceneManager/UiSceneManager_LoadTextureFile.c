/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_Find();
s32 UiTexture_LoadTextureFile();

void UiSceneManager_LoadTextureFile(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = UiObjectRegistry_Find(gUiObjects);
    if (t0 != 0) {
        if (*(u32 *)((u8 *)*(u32 *)(t0 + 0xd0) + 0x4) == 0x52545854) {
            UiTexture_LoadTextureFile(t0, p2, p3);
        }
    }
}

#pragma thumb reset
