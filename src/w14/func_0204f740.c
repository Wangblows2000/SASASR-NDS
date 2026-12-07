#include <nitro/types.h>

extern void *data_027e018c;
s32 func_02042fb8(void *);
void *func_02042ec8(void *);
s32 func_020434ac(void *);
s32 func_02092548(void);
void func_0206c650(void *, s32);

#pragma thumb on
void func_0204f740(void *unused, u8 *o)
{
    if (func_02042fb8(data_027e018c) == 3) {
        if (func_020434ac(func_02042ec8(data_027e018c)) == 6 &&
            ((u8 *)func_02042ec8(data_027e018c))[0x31b6] == 0) {
            func_0206c650(o + 0x14, func_02092548());
            return;
        }
        func_0206c650(o + 0x14, 0);
    }
}
#pragma thumb reset
