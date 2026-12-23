/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOC_Read();
s32 CheckRcode();

void recv(void) {
    s32 t0 = SOC_Read();
    CheckRcode(t0, -1);
}

#pragma thumb reset
