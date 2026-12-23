/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void UiObject_Hide(u8 *p0) {
    s32 t0 = (*(u8 *)((u8 *)p0 + 0xce) & ~1);
    *(u8 *)((u8 *)p0 + 0xce) = t0;
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x3c))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x3c), t0);
}

#pragma thumb reset
