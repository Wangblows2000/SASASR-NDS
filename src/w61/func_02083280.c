#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 x0;
    u16 x2;
    u16 x4;
} UnkObj_02083280;

typedef struct {
    void *x0;
    UnkObj_02083280 *x4;
    u8 x8[0xc];
    u8 x14;
} UnkStruct_02120304;

typedef struct {
    void (*fn[5])(u8 *buf);
} UnkFns_0210de84;

typedef struct {
    u8 b[5];
} UnkBytes5_020fda4c;

extern UnkFns_0210de84 data_0210de84;
extern UnkBytes5_020fda4c data_020fda4c;
extern UnkStruct_02120304 *data_02120304;
extern u8 data_0210deac[];

void *func_0208d638(u32 size, int align);
void func_0207f15c(s32 *a, s32 *b);
s32 func_020e1324(const void *a, const void *b, u32 n);
void func_020d5174(void *dst, s32 v, u32 n);
void func_02083370(void);
void func_0207cae0(s32 a);
void func_0207c708(s32 a, s32 b, s32 c);
void func_0207c818(s32 a);
void *func_0208cf4c(s32 a, s32 b);
UnkObj_02083280 *func_0208cac0(s32 a, s32 b);
void func_02083854(void);
void func_020837dc(void);
void func_0207f11c(void (*fn)(void));
void func_020833f0(void);

void func_02083280(void) {
    UnkFns_0210de84 fns = data_0210de84;
    UnkBytes5_020fda4c tbl = data_020fda4c;
    s32 idx;
    UnkStruct_02120304 *p;

    data_02120304 = func_0208d638(0x18, 4);
    func_0207f15c(&idx, NULL);
    fns.fn[idx](data_02120304->x8);
    p = data_02120304;
    if (func_020e1324(p->x8, data_0210deac, 3) != 0) {
        p->x14 = 3;
    } else {
        func_020d5174(p->x8, 0, 0xc);
        data_02120304->x14 = 0;
    }
    func_02083370();
    func_0207cae0(idx + 0xb);
    func_0207c708(tbl.b[idx], -1, 0);
    func_0207c818(2);
    data_02120304->x0 = func_0208cf4c(0, 0);
    data_02120304->x4 = func_0208cac0(0, 0x3f);
    data_02120304->x4->x4 = (data_02120304->x4->x4 & ~0xc00) | 0xc00;
    func_02083854();
    func_020837dc();
    func_0207f11c(func_020833f0);
}

#pragma thumb reset
