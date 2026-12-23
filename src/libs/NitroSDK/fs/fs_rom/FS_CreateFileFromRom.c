/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 fsi_arc_rom[];
s32 FS_OpenFileDirect();

void FS_CreateFileFromRom(s32 p0, s32 p1, s32 p2) {
    FS_OpenFileDirect(p0, fsi_arc_rom, p1, ((s32)p1 + (s32)p2), 0xffff);
}

#pragma thumb reset
