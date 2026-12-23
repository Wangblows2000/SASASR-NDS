/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WFS_GetBusyBitmap();

void WfsShare_GetBusyBitmap(void) {
    WFS_GetBusyBitmap();
}

#pragma thumb reset
