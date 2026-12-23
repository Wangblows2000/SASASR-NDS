/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiSceneManager[];

void UiObject_RemoveFromUpdateList(u8 *p0) {
    if (((u32)(*(u8 *)((u8 *)p0 + 0xce) << 0x1d) >> 0x1f) == 1) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x2c);
        if (t0 != 0) {
            *(u32 *)((u8 *)t0 + 0x4) = *(u32 *)((u8 *)p0 + 0x28);
        } else {
            *(u32 *)((u8 *)gUiSceneManager + 0x4) = *(u32 *)((u8 *)p0 + 0x28);
        }
        s32 t1 = *(u32 *)((u8 *)p0 + 0x28);
        if (t1 != 0) {
            *(u32 *)((u8 *)t1 + 0x8) = *(u32 *)((u8 *)p0 + 0x2c);
        } else {
            *(u32 *)((u8 *)gUiSceneManager + 0x8) = *(u32 *)((u8 *)p0 + 0x2c);
        }
        *(u32 *)((u8 *)p0 + 0x28) = 0;
        *(u32 *)((u8 *)p0 + 0x2c) = 0;
        *(u8 *)((u8 *)p0 + 0xce) = (*(u8 *)((u8 *)p0 + 0xce) & ~4);
    }
}

#pragma thumb reset
