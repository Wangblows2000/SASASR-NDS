/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void DWCUtilChildSender_StopTask();
s32 DWCUtilTask_Add();

void DWCUtilChildSender_RequestStop(void) {
    DWCUtilTask_Add(0, (u32)DWCUtilChildSender_StopTask, 0, 0x78);
}

#pragma thumb reset
