/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OSi_IrqCallback();

void OSi_IrqTimer0(void) {
    OSi_IrqCallback(4);
}

#pragma thumb reset
