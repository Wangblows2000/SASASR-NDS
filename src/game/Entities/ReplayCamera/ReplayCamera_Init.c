/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Entity_Init();

s32 ReplayCamera_Init(s32 p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x50) = 0;
    Entity_Init(p0, p1);
    return 1;
}

#pragma thumb reset
