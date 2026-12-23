/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiGroup_IsShownByAnim();

s32 UiObject_IsShownByAnim(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd8);
    if (t0 != 0) {
        if (*(u16 *)((u8 *)p0 + 0xcc) == 0) {
            return 0;
        }
        s32 t1 = UiGroup_IsShownByAnim(t0, t0);
        return t1;
    }
    if (*(u16 *)((u8 *)p0 + 0xcc) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
