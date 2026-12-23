/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNSi_SndCaptureEndSleep();

void EndSleep_main(void) {
    NNSi_SndCaptureEndSleep();
}

#pragma thumb reset
