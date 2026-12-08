#include <nitro/types.h>
#include "w49/alarm.h"

extern u8 data_027e0000[];
u32 func_020d64c0(u32 mask);

#pragma thumb on

void func_020d80b8(void) {
    u64 now;
    W49Alarm *next;
    W49AlarmHandler handler;
    W49Alarm *alarm;
    *(volatile u16 *)0x04000106 = 0;
    func_020d64c0(0x10);
    *(u32 *)((u32)data_027e0000 + 0x3ff8) |= 0x10;
    now = func_020d7dd8();
    alarm = data_02129a58.head;
    if (!alarm) {
        return;
    }
    if (now < alarm->fire) {
        func_020d7e5c(alarm);
        return;
    }
    next = alarm->next;
    data_02129a58.head = next;
    if (!next) {
        data_02129a58.tail = 0;
    } else {
        next->prev = 0;
    }
    handler = alarm->handler;
    if (alarm->period == 0) {
        alarm->handler = 0;
    }
    if (handler) {
        handler(alarm->arg);
    }
    if (alarm->period != 0) {
        alarm->handler = handler;
        func_020d7ef8(alarm, 0);
    }
    if (data_02129a58.head) {
        func_020d7e5c(data_02129a58.head);
    }
}

#pragma thumb reset
