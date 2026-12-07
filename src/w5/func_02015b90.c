#include <w5/save.h>

#pragma thumb on
s32 func_02015b90(UnkStruct_Save *p) {
    s32 r = 0;
    u32 i;
    if (p->flag == 0) {
        if (func_020060d4(data_021145d4)) {
            r = -2;
        } else if (!func_02006570(data_021145d4)) {
            r = -2;
        } else {
            func_020d5174(p->data10, 0, 0x48);
            func_02006868(data_021145d4, p->arg);
            while (func_020069b0(data_021145d4)) {}
            if (func_020060d4(data_021145d4)) {
                r = -2;
            } else {
                for (i = 0; i < 3 && r >= 0; i++) {
                    func_02006868(data_021145d4, p->slots[i]);
                    while (func_020069b0(data_021145d4)) {}
                    if (func_020060d4(data_021145d4)) r = -2;
                }
            }
        }
    }
    return r;
}
#pragma thumb reset
