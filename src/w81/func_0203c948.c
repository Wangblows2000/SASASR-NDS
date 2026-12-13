// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct Hash_0203c948 {
    u32 v;
};

struct Disp_0203c948 {
    virtual void v0();
    virtual void v1();
    virtual void v2(int, int);
    u8 pad4[0xe];
    u8 f12;
};

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    void *f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
} UnkStruct_021151f0;

extern "C" {
extern UnkStruct_021151f0 data_021151f0;
extern u8 data_02114f5d;
extern Disp_0203c948 *data_021151c4;
extern char data_02107f64[];
extern char data_02107f74[];
void func_020ce32c(int);
void func_0203c2bc(Disp_0203c948 *, int, int);
void func_0203c34c(Disp_0203c948 *);
void func_0203d1bc(void);
void func_020d6360(int, void (*)(void));
void func_020d649c(int);
void func_020cfe70(void);
void func_020cfe80(void);
void func_020cfe20(void);
void func_020cfe10(void);
void func_020cfe90(void);
void func_020cfea0(void);
void func_020cfc94(int);
void func_020d50b8(u32 v, void *dst, u32 size);
void func_020d003c(void);
void func_020d8488(void);
void func_020cfcac(int);
u32 func_0203b000(Hash_0203c948 *, const char *);
void *func_0203ef94(const char *, Hash_0203c948, int);
void func_0203d52c(void *, int);
u32 func_020d76dc(int);
u32 func_020d76d0(int);
u32 func_02060ab4(void);
u32 func_02060ac0(void);
void func_02060ac8(u32, u32);
void func_02060ae8(u32, u32);
void func_0203cb18(void *);
void func_0203830c(void);
void func_02038c74(void *);
extern void *data_027e0098;

void func_0203c948(void *arg, u8 mode) {
    Hash_0203c948 h;
    u32 lo;
    u32 sz3;
    u32 sz4;
    u16 ime;
    data_021151f0.f24 = 0;
    data_021151f0.f28 = 0;
    data_021151f0.f2c = 0;
    data_021151f0.f30 = 0;
    data_021151f0.f4 = 0;
    data_021151f0.f20 = 0;
    data_021151f0.f1c = 0;
    data_021151f0.f18 = 0;
    data_021151f0.f1 = 0;
    data_021151f0.f0 = 0;
    data_021151f0.f10 = 0;
    data_021151f0.fc = 0;
    data_021151f0.f8 = 0;
    data_02114f5d = 1;
    func_020ce32c(0);
    data_021151f0.f0 = mode;
    data_021151c4->f12 = 1;
    func_0203c2bc(data_021151c4, 0x7fff, 0x1f);
    data_021151c4->v2(1, 0);
    func_0203c34c(data_021151c4);
    func_020d6360(1, func_0203d1bc);
    func_020d649c(1);
    ime = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    func_020ce32c(1);
    func_020cfe70();
    func_020cfe80();
    func_020cfe20();
    func_020cfe10();
    func_020cfe90();
    func_020cfea0();
    func_020cfc94(0x1ff);
    func_020d50b8(0, (void *)0x06800000, 0xa4000);
    func_020d003c();
    func_020d50b8(0xc0, (void *)0x07000000, 0x400);
    func_020d50b8(0, (void *)0x05000000, 0x400);
    func_020d50b8(0xc0, (void *)0x07000400, 0x400);
    func_020d50b8(0, (void *)0x05000400, 0x400);
    func_020cfc94(0x1ff);
    func_020d8488();
    func_020cfcac(0x80);
    *(vu16 *)0x0400100e &= ~3;
    *(vu16 *)0x0400100e &= 0xffbf;
    h.v = func_0203b000(&h, data_02107f64);
    data_021151f0.f14 = func_0203ef94(data_02107f74, h, 2);
    func_0203d52c(data_021151f0.f14, 3);
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & 0xffffe0ff) | 0x800;
    lo = func_020d76dc(3);
    sz3 = func_020d76d0(3) - lo;
    if (sz3 > func_02060ab4()) sz3 = func_02060ab4();
    lo = func_020d76dc(4);
    sz4 = func_020d76d0(4) - lo;
    if (sz4 > func_02060ac0()) sz4 = func_02060ac0();
    func_02060ac8(func_020d76dc(3), sz3);
    func_02060ae8(func_020d76dc(4), sz4);
    func_0203cb18(arg);
    func_0203c2bc(data_021151c4, 0x7fff, 0x1f);
    data_02114f5d = 0;
    func_0203830c();
    func_02038c74(data_027e0098);
}
}

#pragma thumb reset
