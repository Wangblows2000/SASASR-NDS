/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WFS_GetCurrentBitmap();

void WfsShare_GetCurrentBitmap(void) {
    WFS_GetCurrentBitmap();
}

#pragma thumb reset
