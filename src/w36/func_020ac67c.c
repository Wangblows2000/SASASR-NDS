#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

extern char data_021116ac[];
extern char data_02111694[];
extern char data_02111678[];
extern char data_02111698[];

void func_020ac67c(const char *s) {
    s32 a = func_020e49ac(func_020ac43c(s, data_021116ac));
    s32 b = func_020e49ac(func_020ac43c(s, data_02111694));
    s32 c = func_020e49ac(func_020ac43c(s, data_02111678));
    s32 d = func_020e49ac(func_020ac43c(s, data_02111698));
    s32 idx = func_020ac4b0(2, c, b);
    if (idx != -1) {
        func_020ac7c8(idx, a, d, 0, 0);
    }
}

#pragma thumb reset
