/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiObject_dtorBase();

s32 UiGouraudRect_dtor(s32 p0) {
    UiObject_dtorBase();
    return (s32)p0;
}

#pragma thumb reset
