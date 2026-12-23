/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiKeyframeTrack_GetKeyframe(u8 *p0, s32 p1) {
    return (*(u32 *)((u8 *)p0 + 0x4) + ((s32)p1 * 0x28));
}

#pragma thumb reset
