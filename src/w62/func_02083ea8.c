#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    void *f0;
    u8 pad4[0x14 - 0x4];
    void *f14;
    W62Oam *f18[7];
    W62Oam *f34;
    u8 pad38[0x3c - 0x38];
    void *f3c;
    u8 pad40[0x42 - 0x40];
    u8 f42;
    u8 f43;
} UnkSub_02083ea8;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u8 pad6[2];
    UnkSub_02083ea8 *f8;
} UnkObj_02083ea8;

typedef struct {
    u8 pad0[0xe7];
    u8 fe7;
    u8 pade8[0xf4 - 0xe8];
    u8 ff4;
    u8 pad_f5;
    u8 ff6;
} UnkCtx_02083ea8;

extern UnkObj_02083ea8 data_0212030c;
extern s8 data_020fda8b[];

UnkCtx_02083ea8 *func_0208897c(void);
void func_0208410c(void);
void func_02083fcc(void);
s32 func_0207f178(void);
void func_0207c818(s32 a);
void func_0207cb34(void);
void func_02088200(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_020848a0(void);
void func_02085138(void);
void func_020850e4(void);
void func_020853f8(void);
void func_02084134(void);

void func_02083ea8(void) {
    UnkCtx_02083ea8 *p = func_0208897c();
    s32 i;

    data_0212030c.f8 = func_0208d638(0x48, 4);
    data_0212030c.f8->f43 = p->ff6;
    data_0212030c.f8->f42 = 0xc;
    func_0208410c();
    func_02083fcc();
    if (data_0212030c.f1 == 0) {
        func_0207c708(0x30, data_020fda8b[func_0207f178()], p->ff4 + 1);
    } else {
        func_0207c708(0x45, -1, 0);
    }
    func_0207c818(1);
    func_0207cb34();
    func_02088200(2, 0x55, 0xf1, 0x41, data_0212030c.f4 * 0x37 / 0x91);
    data_0212030c.f8->f14 = func_0208cf4c(0, 1);
    for (i = 0; i < 7; i++) {
        data_0212030c.f8->f18[i] = func_0208cac0(0, 0x29);
    }
    switch (p->fe7) {
    case 1:
        data_0212030c.f8->f34 = func_0208cac0(0, 0x50);
        data_0212030c.f8->f34->f4 = (data_0212030c.f8->f34->f4 & ~0xc00) | 0xc00;
        break;
    case 2:
        data_0212030c.f8->f34 = func_0208cac0(0, 0x51);
        data_0212030c.f8->f34->f4 = (data_0212030c.f8->f34->f4 & ~0xc00) | 0xc00;
        break;
    }
    data_0212030c.f8->f3c = func_0208e360(1, func_020850e4, 0, 0x6e);
    data_0212030c.f8->f0 = func_0208e360(0, func_020853f8, 0, 0x78);
    func_020848a0();
    func_02085138();
    func_0207f11c(func_02084134);
}

#pragma thumb reset
