#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
} UnkReq_02052834;

extern u8 *data_027e0064;
void func_02015dd8(u8 *);

#pragma thumb on
void func_02052834(void *unused, UnkReq_02052834 *o)
{
    u8 v = o->fc[0];
    if (v != data_027e0064[0x122]) {
        data_027e0064[0x122] = v;
        func_02015dd8(data_027e0064);
    }
}
#pragma thumb reset
