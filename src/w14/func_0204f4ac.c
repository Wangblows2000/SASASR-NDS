#include <nitro/types.h>

extern void *data_027e018c;
extern u8 *data_02118478;
BOOL func_02042fb8(void *);
void *func_02043154(void *);
void func_02041810(void *);
BOOL func_02042d9c(void *, s32, s32);
u8 *func_02042ecc(void *);
void func_0206c650(void *, s32);

#pragma thumb on
void func_0204f4ac(void *unused, u8 *o)
{
    if (func_02042fb8(data_027e018c) == 0) {
        func_02041810(func_02043154(data_027e018c));
        if (func_02042d9c(data_027e018c, 1, 4)) {
            func_02042ecc(data_027e018c)[0x31d7] = 0;
            data_02118478[0x78c] = 1;
            func_0206c650(o + 0x14, 1);
            return;
        }
    }
    func_0206c650(o + 0x14, 0);
}
#pragma thumb reset
