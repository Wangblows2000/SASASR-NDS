#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

extern char data_0211168c[];
extern char data_02111678[];
extern char data_02111694[];
extern char data_02111698[];
extern char data_0211169c[];
extern char data_021116a4[];

void ProcessGetData(const char *s) {
    s32 a = atoi(value_for_key_safe(s, data_0211168c));
    s32 b = atoi(value_for_key_safe(s, data_02111678));
    s32 c = atoi(value_for_key_safe(s, data_02111694));
    s32 d = atoi(value_for_key_safe(s, data_02111698));
    s32 idx = FindRequest(1, b, c);
    if (idx != -1) {
        s32 e = atoi(value_for_key_safe(s, data_0211169c));
        char *f = strstr(s, data_021116a4);
        const char *str;
        if (f == 0) {
            e = 0;
            str = data_02111668;
        } else {
            str = f + 6;
        }
        CallReqCallback(idx, a, d, str, e);
    }
}

#pragma thumb reset
