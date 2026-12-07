#include <w5/ent40.h>

#pragma thumb on
BOOL func_020157a0(UnkStruct_Ent40 *p) {
    u32 i;
    for (i = 0; i < 0x40; i++) {
        if (!func_020751c8(&p->e[i])) return FALSE;
    }
    return TRUE;
}
#pragma thumb reset
