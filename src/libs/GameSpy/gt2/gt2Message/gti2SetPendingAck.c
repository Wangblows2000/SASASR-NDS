/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 current_time();

void gti2SetPendingAck(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x90) == 0) {
        *(u32 *)((u8 *)p0 + 0x90) = 1;
        s32 t0 = current_time();
        *(u32 *)((u8 *)p0 + 0x94) = t0;
    }
}

#pragma thumb reset
