/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void FSi_RomFatGetArchiveCaps(s32 p0, u8 *p1) {
    *(u32 *)p1 = 0;
}

#pragma thumb reset
