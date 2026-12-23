/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WCM_GetLinkLevel();

void DWC_GetLinkLevel(void) {
    WCM_GetLinkLevel();
}

#pragma thumb reset
