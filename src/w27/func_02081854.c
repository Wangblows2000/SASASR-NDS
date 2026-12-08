#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
} UnkStruct_021202ec;

extern UnkStruct_021202ec data_021202ec;
void func_0208189c(void);
void func_0207cb20(void);
void func_0207c708(s32 a, s32 b, s32 c);
void func_0207c818(s32 a);
void func_0207c864(s32 a);
void func_0207c1b4(s32 a);
void func_0207ec08(void);
void func_02089254(s32 a);
void func_0207f11c(void (*cb)(void));
void func_0208190c(void);

void func_02081854(void) {
    data_021202ec.f2 = 0;
    func_0208189c();
    func_0207cb20();
    func_0207c708(0x36, -1, 0);
    func_0207c818(2);
    func_0207c864(0x22);
    func_0207c1b4(0);
    func_0207ec08();
    func_02089254(0xb);
    func_0207f11c(func_0208190c);
}

#pragma thumb reset
