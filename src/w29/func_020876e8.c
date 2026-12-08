#include <nitro/types.h>

#pragma thumb on

void func_02088654(void);
void func_0207f15c(u32 *a, u32 *b);
void func_02087728(void);
void func_0207c708(s32 a, s32 b, s32 c);
void func_0207cb20(void);
void func_02088d10(void);
void func_0207f11c(u32 fn);
void func_02087770(void);

void func_020876e8(void) {
    u32 v;
    func_02088654();
    func_0207f15c(NULL, &v);
    func_02087728();
    func_0207c708(0x31, -1, 0);
    if (v != 2) {
        func_0207cb20();
    }
    if (v == 1) {
        func_02088d10();
    }
    func_0207f11c((u32)func_02087770);
}

#pragma thumb reset
