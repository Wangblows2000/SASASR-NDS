/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WDS_GetWorkAreaSize(void) {
    return 0x1da0;
}

#pragma thumb reset
