/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OSi_IrqCallback();

void OSi_IrqDma1(void) {
    OSi_IrqCallback(1);
}

#pragma thumb reset
