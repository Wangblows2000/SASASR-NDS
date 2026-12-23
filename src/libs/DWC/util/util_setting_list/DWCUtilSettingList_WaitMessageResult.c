/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMessageBox_GetResult();
s32 DWCUtilSound_PlaySe();
s32 DWCUtilMessageBox_Close();
extern u8 sState_util_setting_list[];
s32 DWCUtilBg_TransferPalette();
void DWCUtilSettingList_WaitMessageClosed();
s32 DWCUtil_SetState();

void DWCUtilSettingList_WaitMessageResult(void) {
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Close();
        DWCUtilBg_TransferPalette(*(u32 *)((u8 *)*(u32 *)((u8 *)sState_util_setting_list + 0x8) + 0xc));
        DWCUtil_SetState((u32)DWCUtilSettingList_WaitMessageClosed);
    }
}

#pragma thumb reset
