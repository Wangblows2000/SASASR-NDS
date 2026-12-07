#include <nitro/types.h>
#include <w14/player.h>

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} UnkEnt_02050aac;

extern u8 *data_027e0064;
s32 func_02041f80(void *, u32);
BOOL func_020751c8(void *);

#pragma thumb on
void func_02050aac(void *unused, UnkReq_w14 *o)
{
    s32 count = 0;
    u32 i;
    for (i = 0; i < 4; i++) {
        if (func_02041f6c(func_02043154(data_027e018c), i)) {
            s32 id = func_02041f80(func_02043154(data_027e018c), i);
            u32 j;
            for (j = 0; j < 0x40; j++) {
                UnkEnt_02050aac *e = (UnkEnt_02050aac *)(data_027e0064 + 0x5cc) + j;
                if (func_020751c8(data_027e0064 + 0x2ac + j * 0xc) && e->f10 == id) {
                    count++;
                    break;
                }
            }
        }
    }
    func_0206c650(o->f14, count);
}
#pragma thumb reset
