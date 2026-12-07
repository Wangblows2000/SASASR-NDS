#include <nitro/types.h>
#include <w13/rand.h>

extern void *data_027e018c;
extern void *data_02118478;
extern UnkRand_w13 data_02115134;
void *func_02043154(void *);
u32 func_02041f94(void *);
BOOL func_02041f6c(void *, u32);
u8 *func_0204ac08(void *, u32, s32);

#pragma thumb on
void func_020504b8(void)
{
    u32 me;
    u32 i = 0;
    for (; i < 4; i++) {
        me = func_02041f94(func_02043154(data_027e018c));
        if (func_02041f6c(func_02043154(data_027e018c), i) && i == me) {
            u32 r;
            r = Rand32_w13(&data_02115134, 0x80);
            func_0204ac08(data_02118478, me, 1)[5] = (u8)((r & 0x7f) | 0x80);
            return;
        }
    }
}
#pragma thumb reset
