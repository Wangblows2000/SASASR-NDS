/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiDrawLayer_dtor();

s32 UiSceneManager_dtor(s32 p0) {
    UiDrawLayer_dtor(((u8 *)p0 + 0xc));
    return (s32)p0;
}

#pragma thumb reset
