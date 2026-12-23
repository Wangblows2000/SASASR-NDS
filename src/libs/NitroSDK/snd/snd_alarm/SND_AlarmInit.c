#include <nitro/types.h>
#include "w187/sndalarm.h"

#pragma thumb on
void SND_AlarmInit(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        sCallbackTable_snd_alarm[i].a = 0;
        sCallbackTable_snd_alarm[i].b = 0;
        sCallbackTable_snd_alarm[i].cnt = 0;
    }
}
#pragma thumb reset
