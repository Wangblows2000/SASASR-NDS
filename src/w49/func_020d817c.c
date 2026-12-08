#include <nitro/types.h>
#include "w49/valarm.h"

void func_020d827c(void);
void func_020d81c8(W49VAlarm *alarm);

#pragma thumb on

void func_020d817c(W49VAlarm *alarm) {
    W49VAlarm *p;
    W49VAlarm *prev;
    for (p = data_02129a64.head; p; p = p->next) {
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
            data_02129a64.head = alarm;
            func_020d827c();
        }
        return;
    }
    func_020d81c8(alarm);
}

#pragma thumb reset
