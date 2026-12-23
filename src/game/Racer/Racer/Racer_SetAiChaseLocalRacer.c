/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Racer_SetAiChaseLocalRacer(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x834) == 1) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x6a0);
        *(u32 *)((u8 *)t0 + 0x70) = (0x40 | *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x6a0) + 0x70));
        *(u8 *)(t0 + 0x84) = 1;
    }
}

#pragma thumb reset
