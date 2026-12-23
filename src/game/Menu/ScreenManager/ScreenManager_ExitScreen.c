/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void ScreenManager_ExitScreen(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x14))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x14));
    }
}

#pragma thumb reset
