#include <nitro/types.h>
#include <w29/obj378.h>

#pragma thumb on

typedef struct {
    u8 v[6];
} UnkTab_020fdec4;

extern UnkTab_020fdec4 data_020fdec4;
extern void *data_021202b8;
extern u8 data_020fde0c[];
extern const u8 data_020fde12[];
extern const u8 data_020fde34[][2];
extern const u16 data_020fde52[];
extern const u16 data_020fde54[];
extern u8 data_020fde18[];

void *func_0207f278(void *a, s32 b, s32 c, s32 d);
void *func_0208d638(u32 size, s32 align);
void func_020ce510(vu16 *reg, s32 plane, s32 evy);
u32 func_0208cadc(s32 a, s32 b, s32 c);
void func_0208c940(u32 obj, s32 a, s32 x, s32 y);
void func_0208c9d8(u32 obj, s32 a, s32 b);
u32 func_0208ce9c(s32 a, s32 b, s32 c, s32 d, u32 *out, s32 e);
u32 func_0208c6f4(s32 a, u32 b, s32 c);
void *func_0207c928(void);
void func_0208d204(u32 w, s32 a, s32 b, s32 c, s32 d, s32 e, void *f, void *text);
void func_0208d284(u32 w, s32 a, s32 b, u32 c, s32 d);
void func_0208d4b4(s32 a, s32 b, s32 c, s32 d);
void func_0208d3d8(s32 a, s32 b, void *c);
void func_0208a254(s32 x);
u32 func_0208e360(s32 a, void (*cb)(void), s32 b, s32 c);
void func_0208a098(void);
void func_0208a0d4(void);

void func_02089e50(s32 a, s32 b, s32 c, s32 d, s32 e) {
    UnkTab_020fdec4 tbl = data_020fdec4;
    u32 out;
    void *text;
    s32 i;

    text = func_0207f278(data_021202b8, a, d, e);
    data_02120378 = func_0208d638(0x20, 4);
    data_02120378->f1c = b;
    data_02120378->f1b = -2;
    data_02120378->f1e = c;
    func_020ce510((vu16 *)0x04000050, 0x1f, 0);
    data_02120378->f0 = func_0208cadc(0, data_020fde0c[b], 0);
    func_0208c940(data_02120378->f0, -1, 0x100, 0);
    func_0208c9d8(data_02120378->f0, -1, 0);
    for (i = 0; i < data_020fde12[b]; i++) {
        data_02120378->f8[i] = func_0208cadc(0, data_020fde34[b][i], 0);
        func_0208c940(data_02120378->f8[i], -1, 0x100, 0);
        func_0208c9d8(data_02120378->f8[i], -1, 0);
    }
    data_02120378->f8[2] = func_0208ce9c(0, 0x20, 0xc, 1, &out, 0);
    data_02120378->f4 = func_0208c6f4(0, out, 0);
    func_0208d204(data_02120378->f8[2], 0, 0, data_020fde52[b * 2], data_020fde54[b * 2], 2, func_0207c928(), text);
    func_0208d284(data_02120378->f8[2], 0x100, 0, data_02120378->f4, 0);
    func_0208d4b4(0, 0, 0x1f, 0);
    func_0208d4b4(0, 1, 0x1f, tbl.v[data_02120378->f1c]);
    func_0208d4b4(0, 3, 0x1f, 1);
    func_0208d3d8(0, 1, data_020fde18);
    func_0208a254(0xc0);
    *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & 0xffff1fff) | 0x6000;
    if (c) {
        data_02120378->f14 = func_0208e360(1, func_0208a098, 0, 0x78);
    } else {
        data_02120378->f14 = func_0208e360(1, func_0208a0d4, 0, 0x78);
    }
}

#pragma thumb reset
