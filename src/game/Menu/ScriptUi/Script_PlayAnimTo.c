/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_PlayAnimTo();

void Script_PlayAnimTo(s32 p0, u8 *p1) {
    UiSceneManager_PlayAnimTo(gUiSceneManager, *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4), ((u32)(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8) << 0x18) >> 0x18));
}

#pragma thumb reset
