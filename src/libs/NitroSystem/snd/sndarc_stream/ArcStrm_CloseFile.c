/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_CloseFile();

void ArcStrm_CloseFile(s32 p0) {
    FS_CloseFile(((u8 *)p0 + 0x64));
}

#pragma thumb reset
