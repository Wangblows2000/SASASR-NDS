#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202e4;

extern UnkStruct_021202e4 data_021202e4;
BOOL func_0208cc0c(s32 a);
void func_0207f398(void);
void func_0207f334(void);
void func_0207f11c(void (*cb)(void));
void func_020814f0(void);

void func_020814b0(void) {
    if (func_0208cc0c(1)) {
        return;
    }
    if (func_0208cc0c(0)) {
        return;
    }
    if (data_021202e4.f0 == 0 && data_021202e4.f1 == 1) {
        func_0207f398();
    } else {
        func_0207f334();
    }
    func_0207f11c(func_020814f0);
}

#pragma thumb reset
