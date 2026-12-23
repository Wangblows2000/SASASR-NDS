/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gt2CloseConnectionHard();

void gt2CloseAllConnectionsHardMap(u8 *p0) {
    gt2CloseConnectionHard(*(u32 *)p0);
}

#pragma thumb reset
