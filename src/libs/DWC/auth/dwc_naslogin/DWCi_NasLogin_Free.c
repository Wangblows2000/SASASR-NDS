/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_Auth_Destroy();

void DWCi_NasLogin_Free(void) {
    DWC_Auth_Destroy();
}

#pragma thumb reset
