#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202e4;

extern UnkStruct_021202e4 data_021202e4;
void func_0208146c(void);
void func_02081470(void);
s32 func_0208a074(void);
void func_02089254(s32 a);
void func_0207f384(void (*cb)(void));
void func_0208a04c(void);
void func_0207f11c(void (*cb)(void));
void func_02081474(void);

void func_02081424(void) {
    s32 n;
    func_0208146c();
    func_02081470();
    switch (func_0208a074()) {
    case 0:
        data_021202e4.f1 = 0;
        n = 7;
        break;
    case 1:
        data_021202e4.f1 = 1;
        n = 0xe;
        break;
    default:
        return;
    }
    func_02089254(n);
    func_0207f384(0);
    func_0208a04c();
    func_0207f11c(func_02081474);
}

#pragma thumb reset
