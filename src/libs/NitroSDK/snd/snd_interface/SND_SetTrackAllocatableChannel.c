/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PushCommand_impl();

void SND_SetTrackAllocatableChannel(s32 p0, s32 p1, s32 p2) {
    PushCommand_impl(9, p0, p1, p2, 0);
}

#pragma thumb reset
