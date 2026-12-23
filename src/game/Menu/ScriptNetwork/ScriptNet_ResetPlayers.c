/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gFrontEnd[];
s32 FrontEnd_ResetPlayers();

void ScriptNet_ResetPlayers(void) {
    s32 t0 = *(u32 *)gFrontEnd;
    if (t0 != 0) {
        FrontEnd_ResetPlayers(t0);
    }
}

#pragma thumb reset
