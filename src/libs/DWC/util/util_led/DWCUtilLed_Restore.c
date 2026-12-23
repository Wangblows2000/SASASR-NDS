/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PMi_SendLEDPatternCommand();

void DWCUtilLed_Restore(void) {
    PMi_SendLEDPatternCommand(1);
}

#pragma thumb reset
