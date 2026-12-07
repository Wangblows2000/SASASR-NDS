#include <nitro/types.h>
#include <w14/player.h>

#pragma thumb on
void func_02050784(void *unused, UnkReq_w14 *o)
{
    u32 idx;
    UnkPlayer_w14 *p;
    if (o->f10 > 1)
        idx = o->fc[1];
    else
        idx = func_02041f94(func_02043154(data_027e018c));
    p = func_0204ac08(data_02118478, idx, 1);
    if (p != 0) {
        if (o->fc[0] == 0)
            p->fa_b3 = 0;
        else
            p->fa_b3 = 1;
    }
}
#pragma thumb reset
