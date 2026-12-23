/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WmInitCore();
extern u8 sSystem_wm_system[];

s32 WM_Init(s32 p0, s32 p1) {
    s32 t0 = WmInitCore(p0, p1, 0xf00);
    if (t0 == 0) {
        *(u16 *)((u8 *)*(u32 *)((u8 *)sSystem_wm_system + 0x4) + 0x16) = 0;
    }
    return t0;
}

#pragma thumb reset
