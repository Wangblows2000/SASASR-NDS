/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_Find();
s32 UiTexture_IsUploadPending();

s32 UiSceneManager_IsTextureLoading(void) {
    s32 t0 = UiObjectRegistry_Find(gUiObjects);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)*(u32 *)(t0 + 0xd0) + 0x4);
        if (t1 == 0x52545854) {
            s32 t2 = UiTexture_IsUploadPending(t0, 0x52545854, t1);
            return t2;
        }
    }
    return 0;
}

#pragma thumb reset
