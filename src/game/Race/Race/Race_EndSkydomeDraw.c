/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gDisplay[];
s32 Display_UpdateProjection();

s32 Race_EndSkydomeDraw(void) {
    Display_UpdateProjection(*(u32 *)gDisplay);
    return 1;
}

#pragma thumb reset
