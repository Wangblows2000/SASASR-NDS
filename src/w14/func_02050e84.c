#include <nitro/types.h>
#include <w14/player.h>

s32 func_02042fb8(void *);

#pragma thumb on
void func_02050e84(void *unused, UnkReq_w14 *o)
{
    if (func_02042fb8(data_027e018c) == 1 || func_02042fb8(data_027e018c) == 2 ||
        func_02042fb8(data_027e018c) == 3) {
        func_0206c650(o->f14, func_0204ac08(data_02118478, o->fc[0], 1)->fa_b0);
        return;
    }
    func_0206c650(o->f14, 0);
}
#pragma thumb reset
