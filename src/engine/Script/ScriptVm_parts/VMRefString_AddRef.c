#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void VMRefString_AddRef(u8 *p0) {
    *(u16 *)p0 = (*(u16 *)p0 + 0x1);
}

#pragma thumb reset
