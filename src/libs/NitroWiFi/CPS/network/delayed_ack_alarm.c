/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sDelayedAckThread_network[];
s32 OS_WakeupThreadDirect();

void delayed_ack_alarm(void) {
    OS_WakeupThreadDirect(sDelayedAckThread_network);
}

#pragma thumb reset
