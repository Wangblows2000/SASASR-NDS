/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void UiObject_ShowAll(u8 *p0) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x48))(p0, 0);
}

#pragma thumb reset
