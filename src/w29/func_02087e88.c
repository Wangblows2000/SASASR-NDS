#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212034c;
s32 func_0208cc0c(s32 a);
BOOL func_0207c3e0(void);
void func_02089abc(void);
void func_0207c240(void);
void func_0208d0dc(s32 a);
void func_0207c790(void);
void func_0208d388(s32 a, s32 b);
void func_0207f128(s32 a, s32 b);
void func_0207f11c(u32 fn);
void func_020864cc(void);
void func_020879ec(void);
void func_02087888(void);

void func_02087e88(void) {
    if (func_0208cc0c(0) == 0) {
        if (data_0212034c == 2 && func_0208cc0c(1) != 0) {
            return;
        }
        if (func_0207c3e0()) {
            func_02089abc();
            func_0207c240();
            func_0208d0dc(0);
            if ((u8)(data_0212034c + 0xfe) <= 1) {
                func_0207c790();
                func_0208d388(1, 1);
            }
            func_0208d388(0, 0x15);
            if (data_0212034c == 2) {
                func_0207f128(2, 1);
                func_0207f11c((u32)func_020864cc);
            } else if (data_0212034c == 3) {
                func_0207f128(2, 1);
                func_0207f11c((u32)func_020879ec);
            } else {
                func_0207f128(0, 0);
                func_0207f11c((u32)func_02087888);
            }
        }
    }
}

#pragma thumb reset
