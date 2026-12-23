/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 thandler[];

void _ZSt9terminatev(void) {
    ((s32 (*)())*(u32 *)thandler)(*(u32 *)thandler);
}

#pragma thumb reset
