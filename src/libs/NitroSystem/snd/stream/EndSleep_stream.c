#include <nitro/types.h>
#include <w44/sndstrm.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void StrmCallback_stream(W44Strm *s, void *arg);
void SND_StartTimer(u32 chMask, u32 a, u32 alarmMask, u32 b);

void EndSleep_stream(W44Strm *s) {
    if (s->flags.started) {
        while (s->curBlock != 0) {
            u32 old = OS_DisableInterrupts();
            StrmCallback_stream(s, (void *)1);
            OS_RestoreInterrupts(old);
        }
        SND_StartTimer(s->chMask, 0, 1 << s->alarm, 0);
    }
}

#pragma thumb reset
