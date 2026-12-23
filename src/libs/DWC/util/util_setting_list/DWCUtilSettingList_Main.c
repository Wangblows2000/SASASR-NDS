/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilSettingList_HandleInput();
s32 DWCUtilSettingList_HandleScrollBar();

void DWCUtilSettingList_Main(void) {
    DWCUtilSettingList_HandleInput();
    DWCUtilSettingList_HandleScrollBar();
}

#pragma thumb reset
