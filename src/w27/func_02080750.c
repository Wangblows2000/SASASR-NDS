#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad[2];
    void *f4;
    void *f8;
} UnkStruct_021202c8;

extern UnkStruct_021202c8 data_021202c8;
BOOL func_0208cc0c(s32 a);
BOOL func_0207c3e0(void);
void func_0208ddfc(void *p);
void func_0207ca58(void);
void func_0207c790(void);
void func_0208c580(void *p);
void func_0208d388(s32 a, s32 b);
void func_0207f128(s32 a, s32 b);
void func_0207f11c(void (*cb)(void));
void func_0207f8a8(void);
void func_02080094(void);
void func_0207fc5c(void);
void func_02080d04(void);

void func_02080750(void) {
    if (func_0208cc0c(1)) {
        return;
    }
    if (func_0208cc0c(0)) {
        return;
    }
    if (!func_0207c3e0()) {
        return;
    }
    func_0208ddfc(data_021202c8.f8);
    func_0207ca58();
    func_0207c790();
    func_0208c580(data_021202c8.f4);
    func_0208d388(1, 1);
    func_0208d388(0, 0x14);
    if (data_021202c8.f1 == 0) {
        func_0207f128(0, 0);
        func_0207f11c(func_0207f8a8);
        return;
    }
    switch (data_021202c8.f0) {
    case 0:
        func_0207f128(0, 1);
        func_0207f11c(func_02080094);
        break;
    case 1:
        func_0207f128(0, 1);
        func_0207f11c(func_0207fc5c);
        break;
    case 2:
        func_0207f128(0, 1);
        func_0207f11c(func_02080d04);
        break;
    }
}

#pragma thumb reset
