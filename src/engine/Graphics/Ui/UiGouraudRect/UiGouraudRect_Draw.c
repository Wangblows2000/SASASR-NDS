/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiGroup_IsShownByAnim();
s32 UiRenderer_DrawGouraudRect();

s32 UiGouraudRect_Draw(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd8);
    if (t0 != 0) {
        s32 t1 = ((u32)(*(u8 *)(t0 + 0xce) << 0x1f) >> 0x1f);
        if (t1 == 0) {
            return 0;
        }
        s32 t2 = UiGroup_IsShownByAnim(t0, t1);
        if (t2 == 0) {
            return 0;
        }
    }
    if (((u32)(*(u8 *)((u8 *)p0 + 0xce) << 0x1f) >> 0x1f) != 0) {
        if (*(u16 *)((u8 *)p0 + 0xcc) != 0) {
            s32 t3 = *(u32 *)((u8 *)p0 + 0xd8);
            if (t3 != 0) {
                if (*(u16 *)(t3 + 0x4e) == 0) {
                    return 0;
                }
            }
            UiRenderer_DrawGouraudRect(((u8 *)p0 + 0x11c), t3, *(u32 *)((u8 *)p0 + 0x154));
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
