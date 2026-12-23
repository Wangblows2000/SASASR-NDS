/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void UiObject_PauseAnim(u8 *p0) {
    s32 t0 = (*(u8 *)((u8 *)p0 + 0xce) & ~8);
    *(u8 *)((u8 *)p0 + 0xce) = t0;
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x44))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x44), t0);
}

#pragma thumb reset
