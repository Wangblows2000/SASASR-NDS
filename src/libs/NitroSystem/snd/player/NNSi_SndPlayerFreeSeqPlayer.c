/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ShutdownPlayer_player();

void NNSi_SndPlayerFreeSeqPlayer(void) {
    ShutdownPlayer_player();
}

#pragma thumb reset
