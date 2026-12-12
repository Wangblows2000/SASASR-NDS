#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 x;
    s32 y;
} Pair_0203e9a4;

typedef struct {
    Pair_0203e9a4 pos;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    u8 pad18[0x10];
    void *f28;
    void *f2c;
    s32 f30;
    void *f34;
} Obj_0203e9a4;

extern Obj_0203e9a4 data_021154f8;
extern Obj_0203e9a4 data_021154b0;
extern u8 data_02115494[];
extern u8 data_02115478[];
extern u8 data_02115540[];
extern const Pair_0203e9a4 data_020ec830;

s32 func_020d012c(void);
s32 func_020d016c(void);
s32 func_020d013c(void);
s32 func_020d017c(void);
void func_0203d9dc(s32 a, s32 b);
void func_0203f4f4(s32 a, s32 b);
void func_0203fe5c(s32 a, s32 b);
void func_020c1614(void);
void func_020c16a4(void *p, s32 a, s32 b, s32 c);
void func_020c2798(void *p);
void func_020c2704(void *p);
void func_020c2790(void *p, void *q);
void func_0203eaac(void);
void func_0203ead4(void);
void func_0203eaf4(void);
void func_0203eac0(void);
void func_0203eae4(void);
void func_0203eafc(void);

void func_0203e9a4(void)
{
    Obj_0203e9a4 *a;
    Obj_0203e9a4 *b;

    func_0203d9dc(1, func_020d012c());
    func_0203d9dc(2, func_020d016c());
    func_0203f4f4(1, func_020d013c());
    func_0203f4f4(2, func_020d017c());
    func_0203fe5c(1, 1);
    func_0203fe5c(2, 1);
    func_020c1614();
    func_020c16a4(data_02115494, 0, 0x80, 0);
    func_020c16a4(data_02115478, 0, 0x80, 1);
    a = &data_021154f8;
    func_020c2798(a);
    b = &data_021154b0;
    func_020c2798(b);
    {
        Pair_0203e9a4 z = { 0, 0 };
        a->pos = z;
    }
    a->f8 = 0x100000;
    a->fc = 0xc0000;
    a->f28 = func_0203eaac;
    a->f2c = func_0203ead4;
    a->f34 = func_0203eaf4;
    a->f14 = 1;
    {
        Pair_0203e9a4 v = { data_020ec830.x, data_020ec830.y };
        b->pos = v;
    }
    b->f8 = 0x100000;
    b->fc = 0xc0000;
    b->f28 = func_0203eac0;
    b->f2c = func_0203eae4;
    b->f34 = func_0203eafc;
    b->f14 = 2;
    func_020c2704(data_02115540);
    func_020c2790(data_02115540, a);
    func_020c2790(data_02115540, b);
}

#pragma thumb reset
