/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilUsbDone_CheckTimer();
s32 DWCUtilUsbDone_unk_02087950();

void DWCUtilUsbDone_Main(void) {
    DWCUtilUsbDone_CheckTimer();
    DWCUtilUsbDone_unk_02087950();
}

#pragma thumb reset
