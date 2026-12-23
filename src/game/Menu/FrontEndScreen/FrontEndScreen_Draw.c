/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gFrontEndScene[];
s32 FrontEndScene_Draw();

void FrontEndScreen_Draw(void) {
    FrontEndScene_Draw(*(u32 *)gFrontEndScene);
}

#pragma thumb reset
