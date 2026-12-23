/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_CancelFile();

void ArcStrm_CancelFile(s32 p0) {
    FS_CancelFile(((u8 *)p0 + 0x64));
}

#pragma thumb reset
