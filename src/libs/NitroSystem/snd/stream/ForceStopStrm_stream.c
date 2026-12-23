#include <nitro/types.h>
#include <w44/sndstrm.h>

#pragma thumb on

void SND_StopTimer(u32 chMask, u32 a, u32 alarmMask, u32 b);
void PM_DeletePreSleepCallback(void *cb);
void PM_DeletePostSleepCallback(void *cb);
u32 SND_GetCurrentCommandTag(void);
void SND_FlushCommand(u32 flags);
void SND_WaitForCommandProc(u32 old);
void ShutdownStrm(W44Strm *s);

void ForceStopStrm_stream(W44Strm *s) {
    if (s->flags.started) {
        u32 old;
        SND_StopTimer(s->chMask, 0, 1 << s->alarm, 0);
        PM_DeletePreSleepCallback(&s->func0);
        PM_DeletePostSleepCallback(&s->func1);
        s->flags.started = 0;
        old = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(old);
    }
    ShutdownStrm(s);
}

#pragma thumb reset
