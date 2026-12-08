#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212034c;
void func_02089298(void);
void func_02089254(s32 a);
void func_02089b48(s32 a);
void func_02089e50(u32 a, s32 b, s32 c, s32 d, s32 e);
void func_0207c410(void);
void func_0207f11c(u32 fn);
void func_02087fe0(void);
void func_02087e28(void);
void func_02088018(void);

void func_02087f2c(s32 sel) {
    if (data_0212034c != 0) {
        return;
    }
    switch (sel) {
    case 0:
        data_0212034c = 3;
        func_02089298();
        func_02089254(0x12);
        func_02089e50(0x10, 1, 1, -1, 0);
        func_0207c410();
        func_0207f11c((u32)func_02087fe0);
        break;
    case 1:
        data_0212034c = 1;
        func_02089298();
        func_0207f11c((u32)func_02087e28);
        break;
    case 2:
        func_02089298();
        func_02089b48(0);
        func_02089e50(0x11, 0, 1, -1, 0);
        func_0207c410();
        func_0207f11c((u32)func_02088018);
        break;
    case 3:
        data_0212034c = 2;
        func_02089298();
        func_02089254(9);
        func_0207f11c((u32)func_02087e28);
        break;
    }
}

#pragma thumb reset
