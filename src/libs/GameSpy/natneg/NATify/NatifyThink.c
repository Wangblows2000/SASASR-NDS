/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NatifyProcessReplies();

void NatifyThink(void) {
    NatifyProcessReplies();
}

#pragma thumb reset
