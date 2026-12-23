/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void WmClearFifoRecvFlag(void) {
    s32 t0 = *(u16 *)0x2ffff96;
    if ((1 & *(u16 *)0x2ffff96) != 0) {
        *(u16 *)0x2ffff96 = (0xfffe & t0);
    }
}

#pragma thumb reset
