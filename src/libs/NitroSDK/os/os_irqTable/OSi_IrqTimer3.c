/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OSi_IrqCallback();

void OSi_IrqTimer3(void) {
    OSi_IrqCallback(7);
}

#pragma thumb reset
