#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

extern char data_0211168c[];
extern char data_02111678[];
extern char data_02111694[];
extern char data_02111698[];
extern char data_0211169c[];
extern char data_021116a4[];

void func_020ac5dc(const char *s) {
    s32 a = func_020e49ac(func_020ac43c(s, data_0211168c));
    s32 b = func_020e49ac(func_020ac43c(s, data_02111678));
    s32 c = func_020e49ac(func_020ac43c(s, data_02111694));
    s32 d = func_020e49ac(func_020ac43c(s, data_02111698));
    s32 idx = func_020ac4b0(1, b, c);
    if (idx != -1) {
        s32 e = func_020e49ac(func_020ac43c(s, data_0211169c));
        char *f = func_020e3a28(s, data_021116a4);
        const char *str;
        if (f == 0) {
            e = 0;
            str = data_02111668;
        } else {
            str = f + 6;
        }
        func_020ac7c8(idx, a, d, str, e);
    }
}

#pragma thumb reset
