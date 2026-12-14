#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1d];
    u8 f1d;
} UnkWork_020867ac;

typedef struct {
    u8 f0;
    u8 pad1[3];
    UnkWork_020867ac *f4;
} UnkStruct_020867ac;

extern UnkStruct_020867ac data_0212032c;
extern const s8 data_020fdb90[];

s32 func_0207c3ac(void);
s32 func_0207f184(void);
void func_02089254(s32 se);
void func_0207c410(void);
void func_0207f654(void);
s32 func_02088c6c(s32 a);
void func_0207c3d4(s32 a);
s32 func_0207f178(void);
void func_02089e50(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_02086b50(void);
void func_02086ba8(void);
void func_02088c80(void);
void func_02086c9c(void);
void func_02086870(void);

void func_020867ac(void) {
    s32 idx;
    s32 k;

    switch (func_0207c3ac()) {
    case 0:
        switch (func_0207f184()) {
        case 0:
            func_02089254(7);
            data_0212032c.f4->f1d = 2;
            break;
        case 1:
            func_0207c410();
            func_0207f11c(func_0207f654);
            return;
        }
        break;
    case 1:
        data_0212032c.f4->f1d = 1;
        if (data_0212032c.f0 >= 4) {
            idx = data_0212032c.f0 - 4;
            if (func_02088c6c(idx) == 0xff) {
                func_02089254(9);
                func_0207c3d4(-1);
                return;
            }
            func_02089254(6);
            k = func_0207f178();
            func_02089e50(0x46, 0, 1, data_020fdb90[k], idx + 1);
            func_02086b50();
            func_0207c410();
            func_0207f11c(func_02086ba8);
            return;
        }
        if (data_0212032c.f0 <= 2) {
            func_02088c80();
        }
        func_02089254(6);
        func_02086c9c();
        break;
    default:
        return;
    }
    func_0207f11c(func_02086870);
}

#pragma thumb reset
