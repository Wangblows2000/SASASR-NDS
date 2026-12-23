#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 RakuRaku_GetMacAddress(void) {
    ((s32 (*)())OS_GetMacAddress)();
    return 1;
}

#pragma thumb reset
