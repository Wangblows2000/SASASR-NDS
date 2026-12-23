/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _ZSt9terminatev();

void duhandler(void) {
    _ZSt9terminatev();
}

#pragma thumb reset
