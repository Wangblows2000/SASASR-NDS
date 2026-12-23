/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsifree();

void gsiCancelResolvingThread(void) {
    gsifree();
}

#pragma thumb reset
