#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *f4;
    void *f8;
    void *fc;
    void *f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    void *f20;
    u32 f24;
    u32 f28;
    u8 pad2c;
    u8 f2d;
    u8 pad2e[2];
    u8 f30[0x34];
    u32 f64;
    char *f68;
    char *f6c;
    u32 f70;
    u32 f74;
    u32 f78;
    u32 f7c;
    u32 f80;
    u32 f84;
    u32 f88;
    u32 f8c;
    u8 f90[0x2f0 - 0x90];
    u8 f2f0[0x350 - 0x2f0];
    u8 f350[0xb28 - 0x350];
    u8 fb28[0x1250 - 0xb28];
} UnkWork_02090e44;

typedef struct {
    UnkWork_02090e44 *dummy;
    UnkWork_02090e44 *w;
} UnkStruct_02120454;

typedef struct {
    u8 pad[0x24];
    u32 f24;
} UnkObj_02090e44;

extern UnkStruct_02120454 data_02120454;
extern char data_0212108c[];
extern char data_0212118c[];

void *func_020758c0(u32 heap, u32 size);
void func_020d5174(void *p, u32 v, u32 size);
void func_02075730(void);
void func_02093d40(void);
void func_02091e88(void);
void func_02092264(void);
void func_02092270(void);
void func_02091a70(void);
void func_020908a0(void *a, UnkObj_02090e44 *obj, void *b, u32 c, u32 d, void *e, void *fn, u32 f);
void func_0208f96c(void *a, void *b, void *c, u32 d, u32 e);
void func_020925f8(void *a, void *b, void *c, void *d, char *e, char *f, u32 g, u32 h);
void func_0209a4ec(void *p);
void func_02091cc0(void);
u32 func_020e378c(const char *s);
void func_020d5208(const void *src, void *dst, u32 size);

void func_02090e44(UnkObj_02090e44 *obj, u32 a1, char *name, u32 sz1, u32 sz2, u32 a5, u32 a6) {
    u32 n;

    data_02120454.w = func_020758c0(4, 0x1250);
    func_020d5174(data_02120454.w, 0, 0x1250);
    func_02075730();
    data_02120454.w->f0 = 0;
    data_02120454.w->f4 = func_02093d40;
    data_02120454.w->f8 = func_02091e88;
    data_02120454.w->fc = func_02092264;
    data_02120454.w->f10 = func_02092270;
    if (sz1 == 0) {
        sz1 = 4;
        sz1 <<= 11;
    }
    data_02120454.w->f14 = sz1;
    if (sz2 == 0) {
        sz2 = 0x2000;
    }
    data_02120454.w->f18 = sz2;
    data_02120454.w->f1c = 0;
    data_02120454.w->f20 = obj;
    data_02120454.w->f24 = 0;
    data_02120454.w->f28 = 0;
    data_02120454.w->f2d = 0;
    data_02120454.w->f64 = 0;
    data_02120454.w->f68 = data_0212108c;
    data_02120454.w->f6c = data_0212118c;
    data_02120454.w->f70 = 0;
    data_02120454.w->f74 = 0;
    data_02120454.w->f78 = 0;
    data_02120454.w->f7c = 0;
    data_02120454.w->f80 = 0;
    data_02120454.w->f84 = 0;
    data_02120454.w->f88 = 0;
    data_02120454.w->f8c = 0;
    func_02091a70();
    func_020908a0(data_02120454.w->f90, obj, &data_02120454.w->f1c, a1, obj->f24, data_02120454.w->f30, func_02091cc0, 0);
    func_0208f96c(data_02120454.w->f2f0, &data_02120454.w->f1c, data_02120454.w->f30, a5, a6);
    func_020925f8(data_02120454.w->f350, &data_02120454.w->f1c, data_02120454.w, &data_02120454.w->f4, data_0212108c, data_0212118c, a5, a6);
    func_0209a4ec(data_02120454.w->fb28);
    if (func_020e378c(name) < 0x100) {
        n = func_020e378c(name);
    } else {
        n = 0xff;
    }
    func_020d5208(name, data_0212118c, n);
    data_0212118c[n] = 0;
}

#pragma thumb reset
