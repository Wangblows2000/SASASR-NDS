/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMoveCancelled_UpdateTimer();
s32 DWCUtilMoveCancelled_unk_02081008();

void DWCUtilMoveCancelled_Main(void) {
    DWCUtilMoveCancelled_UpdateTimer();
    DWCUtilMoveCancelled_unk_02081008();
}

#pragma thumb reset
