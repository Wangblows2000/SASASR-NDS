#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x14];
    u32 f14;
} UnkSlot_0204afd8;

typedef struct {
    u8 pad0[0x10];
    UnkSlot_0204afd8 slots[1];
    u8 pad28[0x174 - 0x28];
    u8 f174[0xb08 - 0x174];
    u32 fb08;
    u8 padb0c[0xc04 - 0xb0c];
    u8 fc04;
    u8 padc05[0x1484 - 0xc05];
    u8 f1484;
} UnkG_0204afd8;

typedef struct {
    u8 pad0[0x338];
    s32 f338;
} UnkObj_0204afd8;

extern UnkG_0204afd8 *data_027e0064;
extern UnkObj_0204afd8 *data_02114d7c;
extern void *data_02114cec;

u32 func_02020810(void *o);
u32 func_02020818(void *o);
u32 func_02020820(void *o);
void *func_0202072c(void *o);
void *func_0201fa44(void *p);
void *func_0201fa5c(void *p, u32 a);
u32 func_0201f728(void *a, void *b);
u32 func_02018660(void *o);
u32 func_0201866c(void *o);
s32 func_02018668(void *o);
BOOL func_02018678(void *o, u32 a);
void func_02015968(void *p, u32 t);
void func_020158a8(void *p, u32 t);
void func_0201306c(void *p, u32 a);

void func_0204afd8(void) {
    u32 t;

    switch (data_027e0064->fb08) {
    case 0:
        if (data_02114d7c->f338 == 4) {
            u32 s = 0;
            s += func_02020810(data_02114d7c) / 10 * 10;
            s += func_02020818(data_02114d7c) * 1000;
            t = s + func_02020820(data_02114d7c) * 100;
        } else {
            u32 s = 0;
            void *a;
            s += func_02020810(data_02114d7c) / 10 * 10;
            s += func_02020818(data_02114d7c) * 1000;
            a = func_0201fa44(func_0202072c(data_02114d7c));
            t = s + func_0201f728(a, func_0201fa5c(func_0202072c(data_02114d7c), 0)) * 100;
        }
        break;
    case 1: {
        u32 s = 0;
        s += func_02020810(data_02114d7c) / 10 * 10;
        t = s + data_027e0064->fc04 * 2000;
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11: {
        u32 a;
        u32 b;
        t = 0;
        a = func_02018660(data_02114cec);
        b = func_0201866c(data_02114cec);
        t += func_02018668(data_02114cec) / 10 * 10;
        t += (b != 0 && func_02018678(data_02114cec, a)) ? 20000 : b * 1000;
        break;
    }
    case 12:
    case 13:
    case 14: {
        u32 s = 0;
        void *a;
        s += func_02020810(data_02114d7c) / 10 * 10;
        s += func_02020818(data_02114d7c) * 1000;
        a = func_0201fa44(func_0202072c(data_02114d7c));
        t = s + func_0201f728(a, func_0201fa5c(func_0202072c(data_02114d7c), 0)) * 100;
        break;
    }
    case 15:
    default:
        t = 0;
        break;
    }
    func_02015968(&data_027e0064->slots[data_027e0064->f1484], t);
    func_020158a8(&data_027e0064->slots[data_027e0064->f1484], t);
    func_0201306c(data_027e0064->f174, data_027e0064->slots[data_027e0064->f1484].f14);
}

#pragma thumb reset
