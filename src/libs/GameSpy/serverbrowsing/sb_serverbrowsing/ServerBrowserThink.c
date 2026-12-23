/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SBQueryEngineThink();
s32 SBListThink();

void ServerBrowserThink(s32 p0) {
    SBQueryEngineThink();
    SBListThink(((u8 *)p0 + 0x4c));
}

#pragma thumb reset
