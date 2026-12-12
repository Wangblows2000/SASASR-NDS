#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    s8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
    void *f4;
} UnkStruct_020870ac;

extern UnkStruct_020870ac data_02120334;

BOOL func_0208cc0c(s32 a);
BOOL func_0207c3e0(void);
void func_0207ca58(void);
void func_0207c790(void);
void func_0208c580(void *p);
void func_0208d388(s32 a, s32 b);
void func_0207f128(s32 a, s32 b);
void func_0207f150(s32 a, s32 b);
void func_02085558(s32 a);
void func_020864cc(void);
void func_02086160(void);
void func_02081854(void);
void func_02085e44(void);
void func_02083ea8(void);

void func_020870ac(void) {
    if (func_0208cc0c(1)) {
        return;
    }
    if (func_0208cc0c(0)) {
        return;
    }
    if (!func_0207c3e0()) {
        return;
    }
    func_0207ca58();
    func_0207c790();
    func_0208c580(data_02120334.f4);
    func_0208d388(1, 1);
    func_0208d388(0, 0x14);
    if (data_02120334.f2 == 0) {
        func_0207f128(2, 0);
        func_0207f11c(func_020864cc);
        return;
    }
    switch (data_02120334.f1) {
    case 0:
        func_0207f128(2, 1);
        func_0207f11c(func_02086160);
        return;
    case 1:
        func_0207f128(2, 1);
        func_0207f11c(func_02081854);
        return;
    case 2:
        func_0207f128(2, 1);
        func_0207f11c(func_02085e44);
        return;
    case 3:
        func_0207f128(2, 0);
        func_0207f150(0, 0);
        func_02085558(1);
        func_0207f11c(func_02083ea8);
        return;
    }
}

#pragma thumb reset
