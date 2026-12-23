/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNSi_SndCaptureBeginSleep();
s32 SND_StopTimer();
s32 SND_GetCurrentCommandTag();
s32 SND_FlushCommand();
s32 SND_WaitForCommandProc();

void BeginSleep_main(void) {
    NNSi_SndCaptureBeginSleep();
    SND_StopTimer(0, 0, 0, 0);
    s32 t0 = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(t0);
}

#pragma thumb reset
