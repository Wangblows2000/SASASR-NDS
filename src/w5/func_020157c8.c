#include <w5/ent40.h>

#pragma thumb on
int func_020157c8(UnkStruct_Ent40 *p) {
    int n = 0;
    u32 i;
    for (i = 0; i < 0x40; i++) {
        if (func_020751c8(&p->e[i])) n++;
    }
    return n;
}
#pragma thumb reset
