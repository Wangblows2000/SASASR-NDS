/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gRace[];

s32 Racer_IsCameraTarget(s32 p0) {
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)gRace + 0x48) + 0x24) == (s32)p0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
