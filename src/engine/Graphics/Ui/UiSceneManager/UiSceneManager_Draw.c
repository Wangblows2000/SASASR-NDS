/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiDrawLayer_Draw();

void UiSceneManager_Draw(s32 p0, s32 p1) {
    s32 t0 = *(u8 *)((u8 *)p0 + 0x40);
    if (t0 == 0) {
        UiDrawLayer_Draw(((u8 *)p0 + 0xc), p1, t0);
    }
}

#pragma thumb reset
