#include <nitro/types.h>
#include <w14/player.h>

#pragma thumb on
void func_020505d8(void *unused, UnkReq_w14 *o)
{
    u32 idx;
    UnkPlayer_w14 *p;
    if (o->f10 > 0)
        idx = *o->fc;
    else
        idx = func_02041f94(func_02043154(data_027e018c));
    p = func_0204ac08(data_02118478, idx, 1);
    if (p != 0)
        func_0206c650(o->f14, p->f9_hi);
}
#pragma thumb reset
