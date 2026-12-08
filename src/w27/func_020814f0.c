#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202e4;

extern UnkStruct_021202e4 data_021202e4;
BOOL func_0207f370(void);
void func_0208d0dc(s32 a);
void func_0208d388(s32 a, s32 b);
void func_0207c790(void);
void func_0207f128(s32 a, s32 b);
void func_0207f11c(void (*cb)(void));
void func_0208109c(void);
void func_020803bc(void);
void func_02080874(void);

void func_020814f0(void) {
    if ((data_021202e4.f0 != 0 || data_021202e4.f1 == 0) && !func_0207f370()) {
        return;
    }
    func_0208d0dc(0);
    func_0208d388(0, 0x15);
    if (data_021202e4.f1 == 0) {
        func_0207c790();
        func_0208d388(1, 1);
    }
    func_0207f128(0, 1);
    if (data_021202e4.f0 != 0) {
        func_0207f11c(func_0208109c);
    } else if (data_021202e4.f1 == 0) {
        func_0208d388(1, 1);
        func_0207f11c(func_020803bc);
    } else {
        func_0207f11c(func_02080874);
    }
}

#pragma thumb reset
