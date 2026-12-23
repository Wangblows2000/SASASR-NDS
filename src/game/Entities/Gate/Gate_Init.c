/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Entity_Init();

s32 Gate_Init(u8 *p0) {
    Entity_Init();
    *(u32 *)((u8 *)p0 + 0x64) = 0;
    *(u32 *)((u8 *)p0 + 0x60) = 0;
    return 1;
}

#pragma thumb reset
