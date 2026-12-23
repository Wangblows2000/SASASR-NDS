/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OSi_IrqCallback();

void OSi_IrqTimer2(void) {
    OSi_IrqCallback(6);
}

#pragma thumb reset
