/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Entity_Init();

s32 DirectionalLight_Init(s32 p0) {
    Entity_Init();
    *(u16 *)((u8 *)p0 + 0x50) = 0x7c1f;
    *(u16 *)((u8 *)p0 + 0x52) = 0x3def;
    return 1;
}

#pragma thumb reset
