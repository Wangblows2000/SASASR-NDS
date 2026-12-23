#include <nitro/types.h>

#pragma thumb on

extern u8 scavenger_thread[];
s32 OS_IsThreadTerminated(void *t);
void send_delayed_acks(void);
void OS_SleepThread(void *q);

void delayed_ack_proc(void) {
    while (OS_IsThreadTerminated(scavenger_thread) == 0) {
        send_delayed_acks();
        OS_SleepThread(0);
    }
}

#pragma thumb reset
