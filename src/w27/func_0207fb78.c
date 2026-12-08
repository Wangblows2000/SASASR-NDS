#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 pad[3];
    void *data;
} UnkStruct_021202bc;

extern UnkStruct_021202bc data_021202bc;
BOOL func_0208cc0c(s32 a);
void func_0207ca58(void);
void func_0207c790(void);
void func_0208c580(void *p);
void func_0208d388(s32 a, s32 b);
void func_0207f128(s32 a, s32 b);
void func_0207f11c(void (*cb)(void));
void func_020864cc(void);
void func_020803bc(void);

void func_0207fb78(void) {
    if (func_0208cc0c(1)) {
        return;
    }
    if (func_0208cc0c(0)) {
        return;
    }
    func_0207ca58();
    func_0207c790();
    func_0208c580(data_021202bc.data);
    func_0208d388(1, 1);
    func_0208d388(0, 0x14);
    switch (data_021202bc.f0) {
    case 0:
        func_0207f128(1, 0);
        func_0207f11c(func_020864cc);
        break;
    case 1:
        func_0207f128(0, 0);
        func_0207f11c(func_020803bc);
        break;
    }
}

#pragma thumb reset
