/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void OSi_AllocateCartridgeBus(void) {
    *(volatile u16 *)0x4000204 = (*(volatile u16 *)0x4000204 & ~0x80);
}

#pragma thumb reset
