/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilAossDone_UpdateTimer();
s32 DWCUtilAossDone_unk_02081cec();

void DWCUtilAossDone_Main(void) {
    DWCUtilAossDone_UpdateTimer();
    DWCUtilAossDone_unk_02081cec();
}

#pragma thumb reset
