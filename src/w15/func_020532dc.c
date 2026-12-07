#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"

#pragma thumb on

typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; } UnkE_020532dc;
typedef struct { u8 pad[0x58]; UnkE_020532dc tab[0x18]; } UnkG_020532dc;
extern UnkG_020532dc *data_027e0064;
void func_0206c650(void *p, s32 v);

void func_020532dc(s32 p0, UnkStruct_w15arg *p1) {
    s32 idx = p1->val[0];
    if (idx < 0x18) {
        UnkE_020532dc *e = &data_027e0064->tab[idx];
        if (e->b2) {
            UnkVar_w15 t;
            t.a = e->b3;
            t.b = 2;
            func_0206c61c(p1->f14, &t);
            func_0206c784(&t);
            return;
        }
    }
    func_0206c650(p1->f14, 0);
}

#pragma thumb reset
