#include <w5/save.h>

#pragma thumb on
BOOL func_02015d34(UnkStruct_Save *p) {
    BOOL r;
    if (p->flag == 0) {
        r = func_02006724(data_021145d4, p->slots2[p->cur2]);
        if (r) {
            while (func_020067c8(data_021145d4)) {}
        }
        return r;
    }
    return FALSE;
}
#pragma thumb reset
