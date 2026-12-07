#include <nitro/types.h>
#include <w14/player.h>

#pragma thumb on
void func_020509c0(void *unused, UnkReq_w14 *o)
{
    s32 best = 0;
    u32 i;
    UnkPlayer_w14 *p;
    s32 v;
    if (o->f10 > 0) {
        i = o->fc[0];
        if (func_02041f6c(func_02043154(data_027e018c), i)) {
            p = func_0204ac08(data_02118478, i, 1);
            if (p != 0)
                best = p->fa_hi;
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (func_02041f6c(func_02043154(data_027e018c), i)) {
                p = func_0204ac08(data_02118478, i, 1);
                if (p != 0) {
                    v = p->fa_hi;
                    if (v > best)
                        best = v;
                }
            }
        }
    }
    func_0206c650(o->f14, best);
}
#pragma thumb reset
