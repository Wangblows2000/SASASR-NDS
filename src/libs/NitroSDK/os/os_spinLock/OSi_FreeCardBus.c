/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void OSi_FreeCardBus(void) {
    *(volatile u16 *)0x4000204 = (((u32)0x4000204 >> 0xf) | *(volatile u16 *)0x4000204);
}

#pragma thumb reset
