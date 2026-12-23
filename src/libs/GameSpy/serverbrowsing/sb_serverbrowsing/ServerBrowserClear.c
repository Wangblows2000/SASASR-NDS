/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ServerBrowserHalt();
s32 SBServerListClear();

void ServerBrowserClear(s32 p0) {
    ServerBrowserHalt();
    SBServerListClear(((u8 *)p0 + 0x4c));
}

#pragma thumb reset
