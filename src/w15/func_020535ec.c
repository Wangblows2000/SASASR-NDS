#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

typedef struct { u8 b[0xc]; } UnkE_020535ec;
typedef struct { u8 pad[0x2ac]; UnkE_020535ec tab[1]; } UnkG_020535ec;
extern UnkG_020535ec *data_027e0064;
BOOL func_020751c8(UnkE_020535ec *e);
void func_0206c650(void *p, s32 v);

void func_020535ec(s32 p0, UnkStruct_w15arg *p1) {
    if (p1->mode > 0) {
        if (func_020751c8(&data_027e0064->tab[p1->val[0]])) {
            func_0206c650(p1->f14, 1);
        } else {
            func_0206c650(p1->f14, 0);
        }
    } else {
        func_0206c650(p1->f14, 0);
    }
}

#pragma thumb reset
