#include <nitro/types.h>
#include "w187/sndalarm.h"

#pragma thumb on
u8 SNDi_SetAlarmHandler(s32 idx, u32 a, u32 b) {
    W187SndAlarm *p = &sCallbackTable_snd_alarm[idx];
    p->a = a;
    p->b = b;
    p->cnt++;
    return *(volatile u8 *)&p->cnt;
}
#pragma thumb reset
