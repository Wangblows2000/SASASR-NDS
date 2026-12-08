#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

extern char data_02111670[];
extern char data_02111678[];
extern char data_0211167c[];

void func_020ac508(const char *s) {
    s32 x = func_020e49ac(func_020ac43c(s, data_02111670));
    s32 y = func_020e49ac(func_020ac43c(s, data_02111678));
    char *z = func_020ac43c(s, data_0211167c);
    s32 flag = 0;
    s32 idx = func_020ac4b0(0, y, 0);
    if (idx != -1) {
        ((W36GsEnt *)func_0209ae60(data_02121050.list, idx))->c = x;
        if (x > 0) {
            flag = 1;
        }
        func_020ac7c8(idx, flag, 0, z, 0);
    }
}

#pragma thumb reset
