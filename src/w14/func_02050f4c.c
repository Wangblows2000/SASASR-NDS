#include <nitro/types.h>

extern void *data_027e018c;
void *func_02043154(void *);
u32 func_02041f94(void *);
void func_020431e4(void *, void *, s32, s32);

#pragma thumb on
void func_02050f4c(void)
{
    u8 buf[8];
    buf[0] = 3;
    buf[1] = func_02041f94(func_02043154(data_027e018c));
    buf[2] = 'H';
    buf[3] = 'E';
    buf[4] = 'L';
    buf[5] = 'L';
    buf[6] = 'O';
    buf[7] = 0;
    func_020431e4(data_027e018c, buf, 8, -1);
}
#pragma thumb reset
