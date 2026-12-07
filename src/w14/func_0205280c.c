#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
} UnkReq_0205280c;

extern u8 *data_027e0064;
void func_02015dd8(u8 *);

#pragma thumb on
void func_0205280c(void *unused, UnkReq_0205280c *o)
{
    u8 v = o->fc[0];
    if (v != data_027e0064[0x121]) {
        data_027e0064[0x121] = v;
        func_02015dd8(data_027e0064);
    }
}
#pragma thumb reset
