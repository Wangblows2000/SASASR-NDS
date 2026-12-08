#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1d];
    u8 f1d;
} UnkWork_0212032c;

typedef struct {
    u8 f0;
    u8 pad1[3];
    UnkWork_0212032c *f4;
} UnkStruct_0212032c;

typedef struct {
    u8 pad0[0xe7];
    u8 fe7;
} UnkStruct_0208897c;

extern UnkStruct_0212032c data_0212032c;
BOOL func_0208cc0c(s32 a);
UnkStruct_0208897c *func_0208897c(void);
void func_0207c38c(void);
void func_0208cc24(s32 a, s32 b, s32 c, s32 d);
void func_0207f11c(void (*cb)(void));
void func_020868f0(void);

void func_0208689c(void) {
    if (func_0208cc0c(1)) {
        return;
    }
    if (data_0212032c.f4->f1d == 1) {
        if (data_0212032c.f0 == 3 || func_0208897c()->fe7 != 0xff) {
            func_0207c38c();
        }
    }
    func_0208cc24(3, 1, 1, 8);
    func_0208cc24(3, 0, 0x14, 8);
    func_0207f11c(func_020868f0);
}

#pragma thumb reset
