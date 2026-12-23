/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gScreenManager[];
s32 ScreenManager_DisableUi();

s32 NetErrorMenu_dtor(s32 p0) {
    ScreenManager_DisableUi(*(u32 *)gScreenManager);
    return (s32)p0;
}

#pragma thumb reset
