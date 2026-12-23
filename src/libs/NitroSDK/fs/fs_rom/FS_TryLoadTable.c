/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 fsi_arc_rom[];
s32 FS_LoadArchiveTables();

void FS_TryLoadTable(s32 p0, s32 p1) {
    FS_LoadArchiveTables(fsi_arc_rom, p0, p1);
}

#pragma thumb reset
