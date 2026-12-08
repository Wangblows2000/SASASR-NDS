#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212033c;
void func_020872cc(void);
void func_0207f15c(s32 *a, s32 *b);
void func_0207c708(s32 a, s32 b, s32 c);
void func_0207c818(s32 a);
void func_0207cb20(void);
void func_0207c864(s32 a);
void func_0207c1b4(s32 a);
void func_0208733c(void);
void func_0207cb70(s32 a);
void func_02089254(s32 a);
void func_0207f11c(void (*cb)(void));
void func_020873a8(void);

void func_02087264(void) {
    s32 v;
    s32 z = 0;
    data_0212033c = z;
    func_020872cc();
    func_0207f15c(NULL, &v);
    if (v == 0) {
        func_0207c708(0x31, -1, z);
    }
    func_0207c818(2);
    if (v == 0) {
        func_0207cb20();
    }
    func_0207c864(0x2c);
    func_0207c1b4(0);
    func_0208733c();
    func_0207cb70(0);
    func_02089254(0xc);
    func_0207f11c(func_020873a8);
}

#pragma thumb reset
