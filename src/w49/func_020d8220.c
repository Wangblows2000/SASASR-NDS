#include <nitro/types.h>
#include "w49/valarm.h"

u32 func_020d83c0(s32 vcount);
void func_020d817c(W49VAlarm *alarm);

#pragma thumb on

void func_020d8220(W49VAlarm *alarm, s16 fire, s16 delay, W49VAlarmHandler handler, void *arg) {
    u32 enabled = func_020d83fc();
    s32 vcount;
    u32 frame;
    if (!alarm || alarm->handler) {
        func_020d86f4();
    }
    vcount = *(volatile u16 *)0x04000006;
    frame = func_020d83c0(vcount);
    alarm->period = FALSE;
    alarm->fire = fire;
    if (fire <= vcount) {
        frame++;
    }
    alarm->frame = frame;
    alarm->delay = delay;
    alarm->arg = arg;
    alarm->canceled = FALSE;
    alarm->handler = handler;
    func_020d817c(alarm);
    func_020d8410(enabled);
}

#pragma thumb reset
