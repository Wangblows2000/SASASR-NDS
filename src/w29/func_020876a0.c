#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120340;
void func_0207f15c(u32 *a, u32 *b);
s32 func_0207f184(void);
void func_0207f11c(u32 fn);
void func_0207f654(void);
void func_020875f4(void);

void func_020876a0(void) {
    u32 v;
    s32 r;
    data_02120340++;
    if (data_02120340 >= 180) {
        func_0207f15c(NULL, &v);
        r = func_0207f184();
        if (r != 0 && r == 1 && v != 0) {
            func_0207f11c((u32)func_0207f654);
            return;
        }
        func_0207f11c((u32)func_020875f4);
    }
}

#pragma thumb reset
