/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SBServerListFindServer();
s32 SBServerListRemoveAt();

void ServerBrowserRemoveServer(s32 p0) {
    s32 t0 = SBServerListFindServer(((u8 *)p0 + 0x4c));
    if (t0 != -1) {
        SBServerListRemoveAt(((u8 *)p0 + 0x4c), t0);
    }
}

#pragma thumb reset
