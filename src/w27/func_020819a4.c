#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    void *f4;
} UnkStruct_021202ec;

extern UnkStruct_021202ec data_021202ec;
void func_02081a28(void);
void func_02081a4c(void);
void func_02081a50(void);
s32 func_0207ece8(void);
void func_0208e3e0(s32 a, void *p);
void func_02089298(void);
void func_02089e50(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_02089254(s32 a);
void func_0207c410(void);
void func_0207f11c(void (*cb)(void));
void func_02081bd4(void);
void func_02081b9c(void);

void func_020819a4(void) {
    func_02081a28();
    func_02081a4c();
    func_02081a50();
    switch (func_0207ece8()) {
    case 0:
        break;
    case 1:
        if (data_021202ec.f4 != NULL) {
            data_021202ec.f0 = 1;
            func_0208e3e0(1, data_021202ec.f4);
            data_021202ec.f4 = NULL;
            func_0207f11c(func_02081bd4);
        }
        break;
    case 2:
        if (data_021202ec.f4 != NULL) {
            func_02089298();
            func_02089e50(0xc, 1, 1, -1, 0);
            func_02089254(9);
            func_0207c410();
            func_0208e3e0(1, data_021202ec.f4);
            data_021202ec.f4 = NULL;
            func_0207f11c(func_02081b9c);
        }
        break;
    }
}

#pragma thumb reset
