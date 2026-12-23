/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WFS_GetStatus();

void WfsShare_StateCallback(void) {
    WFS_GetStatus();
}

#pragma thumb reset
