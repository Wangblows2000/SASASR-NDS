/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Screen_dtorBase();

s32 FrontEndScreen_dtor(s32 p0) {
    Screen_dtorBase();
    return (s32)p0;
}

#pragma thumb reset
