#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
} UnkStruct_02120328;

extern UnkStruct_02120328 data_02120328;
void func_020861b0(void);
void func_0207c708(s32 a, s32 b, s32 c);
void func_0207cb20(void);
void func_0207c818(s32 a);
void func_0207c864(s32 a);
void func_0207c1b4(s32 a);
void func_02088634(void);
void func_0208867c(void);
void func_02089254(s32 a);
void func_0207f11c(void (*cb)(void));
void func_02086220(void);

void func_02086160(void) {
    data_02120328.f2 = 0;
    data_02120328.f0 = 0;
    func_020861b0();
    func_0207c708(0x33, -1, 0);
    func_0207cb20();
    func_0207c818(2);
    func_0207c864(0x33);
    func_0207c1b4(0);
    func_02088634();
    func_0208867c();
    func_02089254(0xa);
    func_0207f11c(func_02086220);
}

#pragma thumb reset
