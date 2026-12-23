/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sRumblePaused[];
extern u8 gGameData[];
s32 VIB_StopPulse();

void Rumble_SetPaused(s32 p0) {
    if ((s32)p0 != *(u8 *)sRumblePaused) {
        if ((s32)p0 != 0) {
            s32 v0 = *(u16 *)0x2fffc40;
            if (*(u16 *)0x2fffc40 == 2) {
                v0 = 1;
            } else {
                v0 = 0;
            }
            if (v0 == 0) {
                s32 t1 = *(u8 *)((u8 *)*(u32 *)gGameData + 0x11c);
                s32 t2 = *(u32 *)gGameData;
                if (t1 != 0) {
                    VIB_StopPulse(t1, t2);
                }
            }
        }
        *(u8 *)sRumblePaused = p0;
    }
}

#pragma thumb reset
