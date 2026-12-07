#include <nitro/types.h>

extern void *data_027e018c;
void *func_02043154(void *);
u32 func_02041f94(void *);
BOOL func_02041f6c(void *, u32);
void func_0206c68c(void *, u32);

#pragma thumb on
void func_0204fd8c(void *unused, u8 *o)
{
    u32 n = 0;
    u32 i;
    if (func_02043154(data_027e018c) != 0) {
        for (i = 0; i < 4; i++) {
            if (i == func_02041f94(func_02043154(data_027e018c)) ||
                func_02041f6c(func_02043154(data_027e018c), i))
                n++;
        }
    }
    func_0206c68c(o + 0x14, n);
}
#pragma thumb reset
