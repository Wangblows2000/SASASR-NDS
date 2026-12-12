#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x40];
    u8 f40;
} UnkSub_02084380;

typedef struct {
    u8 pad0[0x8];
    UnkSub_02084380 *f8;
} UnkObj_02084380;

extern UnkObj_02084380 data_0212030c;
extern u8 data_020fdabc[];

BOOL func_02084af8(s32 a);
void func_02089254(s32 se);
void func_0208447c(s32 a);
void func_020844c8(s32 a);
void func_020853d8(void);
BOOL func_02085494(void);
void func_02089e50(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_02085510(void);
s32 func_02084fc8(s32 a);
void func_02084b5c(s32 a, s32 b, s32 c);
void func_02084d24(void);
void func_020882d4(void);
void func_02084658(void);

void func_02084380(s32 a) {
    if (func_02084af8(a) == 0) {
        func_02089254(9);
        return;
    }
    switch (a) {
    case 2:
    case 3:
        func_02089254(6);
        func_0208447c(((a - 2) ^ 1) != 0);
        return;
    case 7:
    case 8:
        func_02089254(6);
        func_020844c8(((a - 7) ^ 1) != 0);
        return;
    }
    data_0212030c.f8->f40 = a;
    if ((u32)(a - 0xb) <= 1) {
        func_020853d8();
        if (func_02085494() == 0) {
            func_02089254(9);
            func_02089e50(6, 1, 1, -1, 0);
            func_0207f11c(func_02085510);
            return;
        }
        if (a == 0xb) {
            func_02089254(6);
        } else {
            func_02089254(0xe);
        }
    } else if (a == 0xd) {
        func_020853d8();
        func_02089254(7);
    } else {
        func_02089254(6);
        func_02084b5c(0, 1, func_02084fc8(data_020fdabc[a]));
        func_02084d24();
    }
    func_020882d4();
    func_0207f11c(func_02084658);
}

#pragma thumb reset
