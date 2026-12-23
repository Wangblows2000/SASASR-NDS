/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_util_setting_list[];
extern u8 kButtonPalettes_util_setting_list[];
s32 DWCUtilBg_TransferPaletteRow();

void DWCUtilSettingList_HighlightButton(void) {
    DWCUtilBg_TransferPaletteRow(*(u32 *)((u8 *)*(u32 *)((u8 *)sState_util_setting_list + 0x8) + 0x10), *(u8 *)((u8 *)kButtonPalettes_util_setting_list + (*(u8 *)sState_util_setting_list - 0xb)), *(u8 *)((u8 *)kButtonPalettes_util_setting_list + (*(u8 *)sState_util_setting_list - 0xb)));
}

#pragma thumb reset
