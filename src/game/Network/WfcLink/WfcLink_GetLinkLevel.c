/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_GetLinkLevel();

void WfcLink_GetLinkLevel(void) {
    DWC_GetLinkLevel();
}

#pragma thumb reset
