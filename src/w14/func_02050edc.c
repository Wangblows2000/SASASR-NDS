#include <nitro/types.h>
#include <w14/player.h>

s32 func_02042fb8(void *);

#pragma thumb on
void func_02050edc(void *unused, UnkReq_w14 *o)
{
    if (func_02042fb8(data_027e018c) == 1 || func_02042fb8(data_027e018c) == 2 ||
        func_02042fb8(data_027e018c) == 3) {
        UnkPlayer_w14 *p = func_0204ac08(data_02118478, func_02041f94(func_02043154(data_027e018c)), 1);
        if (o->fc[0] != 0)
            p->fa_b0 = 1;
        else
            p->fa_b0 = 0;
        return;
    }
    func_0206c650(o->f14, 0);
}
#pragma thumb reset
