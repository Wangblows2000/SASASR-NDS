#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 id;
    u8 rest[0xc];
} UnkInfo_02080688;

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202c8;

extern UnkStruct_021202c8 data_021202c8;
s32 func_0207c3ac(void);
void func_02089254(s32 a);
void func_02073dec(UnkInfo_02080688 *info);
void func_0207c3d4(s32 a);
void func_02080858(void);
void func_0207f11c(void (*cb)(void));
void func_020806f8(void);

void func_02080688(void) {
    UnkInfo_02080688 info;
    switch (func_0207c3ac()) {
    case 0:
        func_02089254(7);
        break;
    case 1:
        func_02073dec(&info);
        if (data_021202c8.f0 != 0 && info.id == 0) {
            s32 n = 9;
            func_02089254(n);
            func_0207c3d4(n - 10);
            return;
        }
        func_02089254(6);
        func_02080858();
        data_021202c8.f1 = 1;
        break;
    default:
        return;
    }
    func_0207f11c(func_020806f8);
}

#pragma thumb reset
