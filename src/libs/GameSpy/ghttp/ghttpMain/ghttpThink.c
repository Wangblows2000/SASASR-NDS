/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void ghiProcessConnection();
s32 ghiEnumConnections();

void ghttpThink(void) {
    ghiEnumConnections((u32)ghiProcessConnection);
}

#pragma thumb reset
