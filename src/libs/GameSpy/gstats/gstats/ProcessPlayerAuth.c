#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

extern char data_02111670[];
extern char data_02111678[];
extern char data_0211167c[];

void ProcessPlayerAuth(const char *s) {
    s32 x = atoi(value_for_key_safe(s, data_02111670));
    s32 y = atoi(value_for_key_safe(s, data_02111678));
    char *z = value_for_key_safe(s, data_0211167c);
    s32 flag = 0;
    s32 idx = FindRequest(0, y, 0);
    if (idx != -1) {
        ((W36GsEnt *)ArrayNth(sState_gstats.list, idx))->c = x;
        if (x > 0) {
            flag = 1;
        }
        CallReqCallback(idx, flag, 0, z, 0);
    }
}

#pragma thumb reset
