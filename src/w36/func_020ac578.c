#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

extern char data_02111684[];
extern char data_02111678[];

void func_020ac578(const char *s) {
    s32 x = func_020e49ac(func_020ac43c(s, data_02111684));
    s32 idx = func_020ac4b0(3, func_020e49ac(func_020ac43c(s, data_02111678)), 0);
    s32 flag = 0;
    if (idx != -1) {
        ((W36GsEnt *)func_0209ae60(data_02121050.list, idx))->c = x;
        if (x > 0) {
            flag = 1;
        }
        func_020ac7c8(idx, flag, 0, 0, 0);
    }
}

#pragma thumb reset
