#include <nitro/types.h>
#include "libs/Runtime/cplus/exception_support.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void _ZSt9terminatev(void) {
    ((s32 (*)())*(u32 *)thandler)(*(u32 *)thandler);
}

#pragma thumb reset
