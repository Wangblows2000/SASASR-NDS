/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SND_CountFreeCommand();
s32 SND_CountReservedCommand();

s32 SND_CountWaitingCommand(void) {
    s32 t0 = SND_CountFreeCommand();
    s32 t1 = SND_CountReservedCommand();
    return ((0x100 - t0) - t1);
}

#pragma thumb reset
