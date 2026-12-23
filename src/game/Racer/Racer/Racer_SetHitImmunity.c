/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Racer_SetHitImmunity(s32 p0, s32 p1) {
    if (*(u32 *)((u8 *)p0 + 0x834) != 1) {
        *(u32 *)((u8 *)p0 + 0x89c) = p1;
        *(u32 *)((u8 *)p0 + 0x8a0) = 0;
    }
}

#pragma thumb reset
