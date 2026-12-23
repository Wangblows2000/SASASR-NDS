#include <nitro/types.h>
#include "w49/valarm.h"

void OSi_SetNextVAlarm(void);
void OSi_AppendVAlarm(W49VAlarm *alarm);

#pragma thumb on

void OSi_InsertVAlarm(W49VAlarm *alarm) {
    W49VAlarm *p;
    W49VAlarm *prev;
    for (p = OSi_UseVAlarm.head; p; p = p->next) {
        if (p->frame < alarm->frame) {
            continue;
        }
        if (p->frame == alarm->frame && p->fire <= alarm->fire) {
            continue;
        }
        prev = p->prev;
        alarm->prev = prev;
        alarm->next = p;
        p->prev = alarm;
        if (prev) {
            prev->next = alarm;
        } else {
            OSi_UseVAlarm.head = alarm;
            OSi_SetNextVAlarm();
        }
        return;
    }
    OSi_AppendVAlarm(alarm);
}

#pragma thumb reset
