/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_opt_menu[];
extern u8 kItemPaletteRow_util_opt_menu[];
s32 DWCUtilBg_TransferPaletteRow();

void DWCUtilOptMenu_HighlightSelectedItem(void) {
    DWCUtilBg_TransferPaletteRow(*(u32 *)((u8 *)sWork_util_opt_menu + 0x4), *(u8 *)((u8 *)kItemPaletteRow_util_opt_menu + *(u8 *)sWork_util_opt_menu), *(u8 *)((u8 *)kItemPaletteRow_util_opt_menu + *(u8 *)sWork_util_opt_menu));
}

#pragma thumb reset
