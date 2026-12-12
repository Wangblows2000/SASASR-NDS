#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *f38;
    u8 pad3c[0x41 - 0x3c];
    u8 f41;
    u8 pad42[0x45 - 0x42];
    u8 f45;
    u8 f46;
} UnkSub_020844f0;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u8 pad6[2];
    UnkSub_020844f0 *f8;
} UnkObj_020844f0;

extern UnkObj_020844f0 data_0212030c;

s32 func_020882b0(void);
s32 func_020882a4(void);
void func_0207ca58(void);
void func_020848a0(void);
void func_02089254(s32 se);
s32 func_020cda84(s32 a, s32 b);
void func_020851c0(void);
void func_0208500c(void);
void func_02085084(void);

void func_020844f0(void) {
    s32 r;

    if (data_0212030c.f8->f38 != NULL) {
        return;
    }
    if (data_0212030c.f8->f41 != 0) {
        data_0212030c.f8->f41--;
    }
    switch (func_020882b0()) {
    case 0:
        break;
    case 1:
        data_0212030c.f8->f45 = 1;
        break;
    case 2:
        if (data_0212030c.f8->f41 == 0) {
            func_0207ca58();
            data_0212030c.f4 = func_020882a4() * 0x91 / 0x37;
            func_020848a0();
            data_0212030c.f8->f41 = 4;
        }
        break;
    case 3:
        data_0212030c.f8->f45 = 0;
        data_0212030c.f4 = func_020882a4() * 0x91 / 0x37;
        func_02089254(0x13);
        func_020848a0();
        r = func_020cda84(data_0212030c.f4, 0x1d);
        if (r == 0) {
            func_020851c0();
        } else if (r < 0x10) {
            data_0212030c.f8->f38 = func_0208e360(0, func_0208500c, 0, 0x78);
        } else {
            data_0212030c.f8->f38 = func_0208e360(0, func_02085084, 0, 0x78);
        }
        break;
    case 4:
        if (data_0212030c.f4 == 0) {
            if (data_0212030c.f8->f46 == 0) {
                func_02089254(9);
                data_0212030c.f8->f46 = 1;
            }
        } else {
            func_02089254(0x13);
            data_0212030c.f8->f38 = func_0208e360(0, func_0208500c, 0, 0x78);
        }
        break;
    case 6:
        if (data_0212030c.f4 == 0x91) {
            if (data_0212030c.f8->f46 == 0) {
                func_02089254(9);
                data_0212030c.f8->f46 = 1;
            }
        } else {
            func_02089254(0x13);
            data_0212030c.f8->f38 = func_0208e360(0, func_02085084, 0, 0x78);
        }
        break;
    case 5:
    case 7:
        data_0212030c.f8->f46 = 0;
        break;
    }
}

#pragma thumb reset
