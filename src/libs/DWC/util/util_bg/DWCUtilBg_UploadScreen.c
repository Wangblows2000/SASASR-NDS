/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_bg[];
s32 DC_FlushRange();
s32 GX_LoadBG2Scr();

void DWCUtilBg_UploadScreen(void) {
    s32 t0 = *(u32 *)sWork_util_bg;
    if (*(u8 *)((u8 *)*(u32 *)sWork_util_bg + 0x604) != 0) {
        DC_FlushRange((t0 + 0x4), 0x600);
        GX_LoadBG2Scr((*(u32 *)sWork_util_bg + 0x4), 0, 0x600);
        *(u8 *)((u8 *)*(u32 *)sWork_util_bg + 0x604) = 0;
    }
}

#pragma thumb reset
