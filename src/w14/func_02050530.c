#include <nitro/types.h>
#include <w14/player.h>

#pragma thumb on
void func_02050530(void *unused, UnkReq_w14 *o)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        if (func_02041f6c(func_02043154(data_027e018c), i)) {
            UnkPlayer_w14 *p = func_0204ac08(data_02118478, i, 1);
            u8 b = p->f5;
            if (b & 0x80) {
                UnkVal_w14 v;
                v.val = (u8)(b & 0x7f);
                v.type = 2;
                func_0206c61c(o->f14, &v);
                func_0206c784(&v);
                return;
            }
        }
    }
}
#pragma thumb reset
