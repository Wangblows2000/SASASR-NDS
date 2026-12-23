/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 SNDi_CallAlarmHandler();
s32 OS_RestoreInterrupts();

void PxiFifoCallback_snd_command(s32 p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    SNDi_CallAlarmHandler(p1);
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
