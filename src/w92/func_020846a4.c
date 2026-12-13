#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 x0;
    u8 pad4[4];
    void *x8;
    void *xc[2];
    u8 pad14[4];
    void *x18[7];
    void *x34;
    void *x38;
    u32 x3c;
    u8 x40;
} UnkSub_020846a4;

typedef struct {
    u8 x0;
    u8 x1;
    u8 pad2[2];
    u16 x4;
    u8 pad6[2];
    UnkSub_020846a4 *x8;
} UnkObj_0212030c;

typedef struct {
    u8 pad0[0xc0];
    u32 xc0;
    u32 xc4;
    u8 xc8[8];
    u8 xd0;
    u8 padd1[0x1f];
    u8 xf0[4];
    u8 xf4;
    u8 xf5;
    u8 xf6;
} UnkStruct_0208897c;

extern UnkObj_0212030c data_0212030c;
extern u8 data_0210df94[];

BOOL func_0208cc0c(s32 a);
void func_0208e3e0(s32 a, u32 b);
void func_0208ddfc(void *p);
void func_0208827c(void);
void func_0208d0dc(s32 a);
void func_0207ca58(void);
void func_0207c790(void);
void func_020880d8(void);
void func_0208c580(void *p);
void func_0207c7f0(void *p, void (*cb)(void));
void func_020cef10(void);
void func_0208d388(s32 a, s32 b);
void func_0207f150(s32 a, s32 b);
void func_0207f128(s32 a, s32 b);
void func_0207f11c(void (*fn)(void));
UnkStruct_0208897c *func_0208897c(void);
u8 func_02074000(void *p);
void func_020d5174(void *dst, s32 v, u32 n);
void func_02088c80(u8 a);
void func_0208d650(void *p);
void func_02082b54(void);
void func_02083280(void);
void func_02087264(void);
void func_02085564(void);
void func_020864cc(void);
void func_02086d18(void);

void func_020846a4(void) {
    s32 i;
    s32 n;
    UnkStruct_0208897c *p;

    if (func_0208cc0c(1) || func_0208cc0c(0)) {
        return;
    }
    func_0208e3e0(0, data_0212030c.x8->x0);
    func_0208e3e0(1, data_0212030c.x8->x3c);
    for (i = 0; i < 7; i++) {
        func_0208ddfc(data_0212030c.x8->x18[i]);
    }
    if (data_0212030c.x8->x34 != NULL) {
        func_0208ddfc(data_0212030c.x8->x34);
    }
    func_0208827c();
    func_0208d0dc(0);
    func_0207ca58();
    if (data_0212030c.x8->x40 != 0xc) {
        func_0207c790();
    }
    func_020880d8();
    func_0208c580(data_0212030c.x8->x8);
    for (i = 0; i < 2; i++) {
        func_0208c580(data_0212030c.x8->xc[i]);
    }
    func_0207c7f0(data_0210df94, func_020cef10);
    func_0208d388(1, 1);
    func_0208d388(0, 0x1d);
    *(vu32 *)0x04000010 = 0;
    *(vu32 *)0x04000018 = 0;
    *(vu16 *)0x0400000c = (*(vu16 *)0x0400000c & 0x43) | 0xe10;
    switch (data_0212030c.x8->x40) {
    case 0:
    case 1:
        func_0207f150(data_0212030c.x8->x40, 0);
        func_0207f128(2, 0);
        func_0207f11c(func_02082b54);
        break;
    case 4:
    case 5:
    case 6:
    case 9:
    case 10:
        n = data_0212030c.x8->x40 - 4;
        if (data_0212030c.x8->x40 >= 9) {
            n -= 2;
        }
        func_0207f128(2, 0);
        func_0207f150(n, 0);
        func_0207f11c(func_02083280);
        break;
    case 11:
        p = func_0208897c();
        p->xd0 = func_02074000(p->xf0);
        if (p->xf5) {
            func_020d5174(&p->xc0, 0, 4);
            func_020d5174(&p->xc4, 0, 4);
            func_020d5174(p->xf0, 0, 4);
            p->xd0 = 0;
        }
        if (p->xf6) {
            func_020d5174(p->xc8, 0, 8);
        }
        func_0207f128(2, 0);
        func_0207f150(0, 0);
        func_0207f11c(func_02087264);
        break;
    case 12:
        func_0207f128(0, 0);
        func_0207f11c(func_02085564);
        break;
    case 13:
        if (data_0212030c.x1 == 0) {
            func_0207f128(2, 1);
            func_0207f11c(func_020864cc);
        } else {
            func_02088c80(func_0208897c()->xf4);
            func_0207f128(0, 1);
            func_0207f11c(func_02086d18);
        }
        break;
    }
    func_0208d650(&data_0212030c.x8);
}

#pragma thumb reset
