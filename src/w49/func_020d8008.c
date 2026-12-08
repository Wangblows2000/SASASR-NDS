#include <nitro/types.h>
#include "w49/alarm.h"

#pragma thumb on

void func_020d8008(W49Alarm *alarm, u64 start, u64 period, W49AlarmHandler handler, void *arg) {
    u32 enabled;
    if (!alarm || alarm->handler) {
        func_020d86f4();
    }
    enabled = func_020d83fc();
    alarm->period = period;
    alarm->start = start;
    alarm->handler = handler;
    alarm->arg = arg;
    func_020d7ef8(alarm, 0);
    func_020d8410(enabled);
}

#pragma thumb reset
