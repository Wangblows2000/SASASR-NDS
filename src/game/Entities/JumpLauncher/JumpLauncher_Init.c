/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Entity_Init();

s32 JumpLauncher_Init(u8 *p0) {
    Entity_Init();
    *(u32 *)((u8 *)p0 + 0x50) = -1;
    *(u32 *)((u8 *)p0 + 0x54) = 0;
    return 1;
}

#pragma thumb reset
