#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
} UnkStruct_02120328;

typedef struct {
    u8 pad0[0x28];
    u8 f28;
    u8 pad29;
} UnkEntry_020862b8;

extern UnkStruct_02120328 data_02120328;
void func_02089298(void);
s32 func_02088790(UnkEntry_020862b8 **out);
void func_02089e50(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_02089254(s32 a);
void func_0207c410(void);
void func_0207f11c(void (*cb)(void));
void func_02086494(void);
void func_020863b0(void);

void func_020862b8(void) {
    UnkEntry_020862b8 *list;
    s32 n;
    s32 i;
    data_02120328.f2++;
    if (data_02120328.f2 < 300) {
        return;
    }
    func_02089298();
    n = func_02088790(&list);
    if (n == 0) {
        data_02120328.f0 = 2;
        func_02089e50(0xf, 1, 1, -1, 0);
        func_02089254(0x12);
        func_0207c410();
        func_0207f11c(func_02086494);
        return;
    }
    for (i = 0; i < n; i++) {
        if (list[i].f28 != 2) {
            break;
        }
    }
    if (i == n) {
        data_02120328.f0 = 3;
        func_02089e50(0xe, 1, 1, -1, 0);
        func_02089254(0x12);
        func_0207c410();
        func_0207f11c(func_02086494);
        return;
    }
    data_02120328.f0 = 1;
    func_02089254(0xf);
    func_0207f11c(func_020863b0);
}

#pragma thumb reset
