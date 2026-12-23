/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiDrawLayer_ctor();

s32 UiSceneManager_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    UiDrawLayer_ctor(((u8 *)p0 + 0xc));
    *(u8 *)((u8 *)p0 + 0x40) = 0;
    *(u32 *)((u8 *)p0 + 0x38) = 0;
    return (s32)p0;
}

#pragma thumb reset
