#include <nitro/types.h>

extern void *data_027e018c;
s32 func_02042fb8(void *);
void *func_02042ec8(void *);
void *func_02042ecc(void *);
void func_020471e8(void *);
void func_0204720c(void *);
void func_02043ad4(void *);

#pragma thumb on
void func_02050118(void)
{
    if (func_02042fb8(data_027e018c) == 1) {
        func_020471e8(func_02042ecc(data_027e018c));
        func_0204720c(func_02042ecc(data_027e018c));
    } else if (func_02042fb8(data_027e018c) == 3) {
        func_02043ad4(func_02042ec8(data_027e018c));
    }
}
#pragma thumb reset
