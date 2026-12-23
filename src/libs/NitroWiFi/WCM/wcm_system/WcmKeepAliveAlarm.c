/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WCMi_ResetKeepAliveAlarm();

void WcmKeepAliveAlarm(void) {
    WCMi_ResetKeepAliveAlarm();
}

#pragma thumb reset
