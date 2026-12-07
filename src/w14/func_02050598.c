#include <nitro/types.h>
#include <w14/player.h>

#pragma thumb on
void func_02050598(void *unused, UnkReq_w14 *o)
{
    UnkPlayer_w14 *p = func_0204ac08(data_02118478, func_02041f94(func_02043154(data_027e018c)), 1);
    if (p != 0)
        p->f9_hi = (u8)*o->fc;
}
#pragma thumb reset
