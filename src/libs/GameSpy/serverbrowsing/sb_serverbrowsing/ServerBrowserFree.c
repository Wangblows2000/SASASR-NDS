/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SBServerListCleanup();
s32 SBEngineCleanup();
s32 gsifree();

void ServerBrowserFree(s32 p0) {
    SBServerListCleanup(((u8 *)p0 + 0x4c));
    SBEngineCleanup(p0);
    gsifree(p0);
}

#pragma thumb reset
