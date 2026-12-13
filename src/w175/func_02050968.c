#include <nitro/types.h>
#include "w14/player.h"
#pragma thumb on
void func_02050968(void *self, UnkReq_w14 *r)
{
    u32 id = func_02041f94(func_02043154(data_027e018c));
    u32 v = (u8)r->fc[0] & 3;
    u8 *pl = (u8 *)func_0204ac08(data_02118478, id, 1);
    if (pl != NULL)
        pl[0xa] = (pl[0xa] & ~0xc0) | ((v << 30) >> 24);
    ((u8 *)func_02043154(data_027e018c))[0x46c] = v;
}
#pragma thumb reset
