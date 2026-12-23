/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWFSiWork[];

s32 WFS_GetStatus(void) {
    return *(u32 *)sWFSiWork;
}

#pragma thumb reset
