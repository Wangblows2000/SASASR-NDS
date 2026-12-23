/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Sprite_Draw();
s32 LapTimesPanel_Draw();

void ResultsPanel_Draw(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x9c) == 5) {
        Sprite_Draw(*(u32 *)((u8 *)p0 + 0xb0));
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)p0 + 0x9c);
        if (t1 >= 2) {
            LapTimesPanel_Draw(t0, t1);
        }
    }
}

#pragma thumb reset
