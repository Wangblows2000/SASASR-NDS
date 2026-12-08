#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
} UnkStruct_02120328;

typedef struct {
    u8 pad0[0xf4];
    u8 ff4;
} UnkStruct_0208897c;

extern UnkStruct_02120328 data_02120328;
BOOL func_0208cc0c(s32 a);
BOOL func_0207c3e0(void);
BOOL func_02088730(void);
void func_0207c240(void);
void func_0208d0dc(s32 a);
void func_0207c790(void);
void func_0208d388(s32 a, s32 b);
void func_02088654(void);
UnkStruct_0208897c *func_0208897c(void);
void func_02088c80(u8 a);
void func_0207f128(s32 a, s32 b);
void func_0207f150(s32 a, s32 b);
void func_0207f11c(void (*cb)(void));
void func_02086d18(void);
void func_02081d88(void);

void func_02086400(void) {
    if (func_0208cc0c(1)) {
        return;
    }
    if (func_0208cc0c(0)) {
        return;
    }
    if (!func_0207c3e0()) {
        return;
    }
    while (!func_02088730()) {
    }
    func_0207c240();
    func_0208d0dc(0);
    func_0207c790();
    func_0208d388(1, 1);
    func_0208d388(0, 0x15);
    if (data_02120328.f0 != 1) {
        func_02088654();
        func_02088c80(func_0208897c()->ff4);
        func_0207f128(2, 1);
        func_0207f11c(func_02086d18);
        return;
    }
    func_0207f128(0, 1);
    func_0207f150(0, 0);
    func_0207f11c(func_02081d88);
}

#pragma thumb reset
