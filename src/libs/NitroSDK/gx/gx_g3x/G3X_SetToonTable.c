/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MIi_CpuCopy16();

void G3X_SetToonTable(s32 p0) {
    MIi_CpuCopy16(p0, 0x4000380, 0x40);
}

#pragma thumb reset
