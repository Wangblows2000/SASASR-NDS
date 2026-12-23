/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PushCommand_impl();

void SND_StopSeq(s32 p0) {
    PushCommand_impl(1, p0, 0, 0, 0);
}

#pragma thumb reset
