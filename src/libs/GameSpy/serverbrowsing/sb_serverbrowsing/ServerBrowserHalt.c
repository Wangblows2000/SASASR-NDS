/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SBServerListDisconnect();
s32 SBEngineHaltUpdates();

void ServerBrowserHalt(s32 p0) {
    SBServerListDisconnect(((u8 *)p0 + 0x4c));
    SBEngineHaltUpdates(p0);
}

#pragma thumb reset
