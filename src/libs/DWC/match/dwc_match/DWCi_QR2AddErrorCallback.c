/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_HandleQR2Error();

void DWCi_QR2AddErrorCallback(void) {
    DWCi_HandleQR2Error();
}

#pragma thumb reset
