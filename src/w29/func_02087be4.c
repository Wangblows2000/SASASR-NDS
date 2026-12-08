#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120348;
s32 func_0208cc0c(s32 a);
BOOL func_0207c3e0(void);
void func_0208d0dc(s32 a);
void func_0207c790(void);
void func_0208d388(s32 a, s32 b);
void func_0207f128(s32 a, s32 b);
void func_0207f11c(u32 fn);
void func_020864cc(void);
void func_02087c7c(void);

void func_02087be4(void) {
    if (func_0208cc0c(0) == 0) {
        if (data_02120348 == 0 && func_0208cc0c(1) != 0) {
            return;
        }
        if (func_0207c3e0()) {
            func_0208d0dc(0);
            if (data_02120348 == 0) {
                func_0207c790();
                func_0208d388(1, 1);
            }
            func_0208d388(0, 0x15);
            if (data_02120348 == 0) {
                func_0207f128(2, 1);
                func_0207f11c((u32)func_020864cc);
            } else {
                func_0207f128(2, 1);
                func_0207f11c((u32)func_02087c7c);
            }
        }
    }
}

#pragma thumb reset
