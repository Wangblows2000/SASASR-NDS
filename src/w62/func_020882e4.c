#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x14];
    u8 f14[4];
    u8 f18;
    u8 pad19;
    u8 f1a;
    u8 f1b;
    u8 f1c;
    u8 f1d;
    u8 f1e;
} UnkStruct_020882e4;

extern UnkStruct_020882e4 *data_0212035c;

s32 func_0208850c(void);
void func_02089254(s32 se);
void func_0208926c(s32 a);
void func_0208db44(void *p);
void func_020884ac(s32 a);
void func_020884c8(void);
void func_020883cc(void);
s32 func_02088568(s32 a);

void func_020882e4(void) {
    data_0212035c->f1d = 0;
    switch (data_0212035c->f1c) {
    case 0:
        if (data_0212035c->f1e != 0) {
            break;
        }
        switch (func_0208850c()) {
        case 0:
            break;
        case 1:
            if (data_0212035c->f1b == 0) {
                break;
            }
            func_02089254(0x16);
            func_0208926c(0);
            data_0212035c->f1d = 1;
            func_0208db44(data_0212035c->f14);
            data_0212035c->f18 = data_0212035c->f1a;
            data_0212035c->f1c = 1;
            break;
        case 2:
            func_020884ac(2);
            break;
        case 3:
            func_020884ac(3);
            break;
        case 4:
            func_020884c8();
            break;
        }
        break;
    case 1:
        func_020883cc();
        break;
    case 2:
        if (func_02088568(2) != 2) {
            data_0212035c->f1d = 5;
            data_0212035c->f1c = 0;
            break;
        }
        if (func_0208850c() == 2) {
            func_020884ac(2);
        }
        break;
    case 3:
        if (func_02088568(3) != 3) {
            data_0212035c->f1d = 7;
            data_0212035c->f1c = 0;
            break;
        }
        if (func_0208850c() == 3) {
            func_020884ac(3);
        }
        break;
    }
}

#pragma thumb reset
