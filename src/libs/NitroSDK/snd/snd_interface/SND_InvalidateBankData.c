/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PushCommand_impl();

void SND_InvalidateBankData(s32 p0, s32 p1) {
    PushCommand_impl(0x1f, p0, p1, 0, 0);
}

#pragma thumb reset
