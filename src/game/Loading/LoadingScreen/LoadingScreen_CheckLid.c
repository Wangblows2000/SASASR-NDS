/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sLoadingScreen[];
extern u8 gPad[];
s32 Pad_UpdateLid();

void LoadingScreen_CheckLid(void) {
    s32 t0 = *(u8 *)((u8 *)sLoadingScreen + 0x1);
    if (t0 != 0) {
        if (*(u8 *)sLoadingScreen != 0) {
            s32 t1 = *(u32 *)gPad;
            if (t1 != 0) {
                Pad_UpdateLid(t1, t0);
            }
        }
    }
}

#pragma thumb reset
