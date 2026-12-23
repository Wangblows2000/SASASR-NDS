/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void UiObject_ResumeAnim(u8 *p0) {
    s32 t0 = (*(u8 *)((u8 *)p0 + 0xce) | 8);
    *(u8 *)((u8 *)p0 + 0xce) = t0;
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x40))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x40), t0);
}

#pragma thumb reset
