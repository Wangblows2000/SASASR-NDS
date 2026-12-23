#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

extern char data_021116ac[];
extern char data_02111694[];
extern char data_02111678[];
extern char data_02111698[];

void ProcessSetData(const char *s) {
    s32 a = atoi(value_for_key_safe(s, data_021116ac));
    s32 b = atoi(value_for_key_safe(s, data_02111694));
    s32 c = atoi(value_for_key_safe(s, data_02111678));
    s32 d = atoi(value_for_key_safe(s, data_02111698));
    s32 idx = FindRequest(2, c, b);
    if (idx != -1) {
        CallReqCallback(idx, a, d, 0, 0);
    }
}

#pragma thumb reset
