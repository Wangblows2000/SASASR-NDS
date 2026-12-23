/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FSi_SendCommand();

void FS_CloseFile(s32 p0) {
    FSi_SendCommand(p0, 8, 1);
}

#pragma thumb reset
