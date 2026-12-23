/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PushCommand_impl();

void SND_SetOutputSelector(s32 p0, s32 p1, s32 p2, s32 p3) {
    PushCommand_impl(0x19, p0, p1, p2, p3);
}

#pragma thumb reset
