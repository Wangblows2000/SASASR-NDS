/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOC_Close();
s32 CheckRcode();

void closesocket(void) {
    s32 t0 = SOC_Close();
    CheckRcode(t0, -1);
}

#pragma thumb reset
