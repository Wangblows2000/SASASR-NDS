/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void OSi_AllocateCardBus(void) {
    *(volatile u16 *)0x4000204 = (-2049 & *(volatile u16 *)0x4000204);
}

#pragma thumb reset
