#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

extern char data_02111684[];
extern char data_02111678[];

void ProcessGetPid(const char *s) {
    s32 x = atoi(value_for_key_safe(s, data_02111684));
    s32 idx = FindRequest(3, atoi(value_for_key_safe(s, data_02111678)), 0);
    s32 flag = 0;
    if (idx != -1) {
        ((W36GsEnt *)ArrayNth(sState_gstats.list, idx))->c = x;
        if (x > 0) {
            flag = 1;
        }
        CallReqCallback(idx, flag, 0, 0, 0);
    }
}

#pragma thumb reset
