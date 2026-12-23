#include <nitro/types.h>
#include "libs/NitroSDK/ctrdg/ctrdg_common.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 CTRDGi_IsExistingAtInit(void) {
    if (*(u16 *)0x2fffc30 != 0xffff) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
