/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilTask_DeleteNow();

void DWCUtilTask_Delete(void) {
    DWCUtilTask_DeleteNow();
}

#pragma thumb reset
