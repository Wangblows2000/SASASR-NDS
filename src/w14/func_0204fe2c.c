#include <nitro/types.h>

extern void *data_027e018c;
s32 func_02042fb8(void *);
void *func_02042ec8(void *);
void *func_02042ecc(void *);
s32 func_02043994(void *);
s32 func_020472a4(void *);
void func_0206c650(void *, s32);

#pragma thumb on
void func_0204fe2c(void *unused, u8 *o)
{
    switch (func_02042fb8(data_027e018c)) {
    case 3:
        func_0206c650(o + 0x14, func_02043994(func_02042ec8(data_027e018c)));
        break;
    case 1:
        func_0206c650(o + 0x14, func_020472a4(func_02042ecc(data_027e018c)));
        break;
    }
}
#pragma thumb reset
