/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OS_IRQTable[];

void NetErrorScreen_VBlankIntr(void) {
    *(u32 *)((u8 *)OS_IRQTable + 0x3ff8) = (1 | *(u32 *)((u8 *)OS_IRQTable + 0x3ff8));
}

#pragma thumb reset
