#include <nitro/types.h>

typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
} UnkStruct_02114fcc_02038c74;

typedef struct {
    u8 pad0[0x68];
    u32 f68;
} UnkStruct_027e011c_02038c74;

typedef struct {
    u8 pad0[8];
    fx32 f8;
    u8 padc[0x14 - 0xc];
    u8 f14;
    u8 pad15[3];
    s32 f18;
    u8 pad1c[0x24 - 0x1c];
    fx32 f24;
    fx32 f28;
} Obj_02038c74;

extern UnkStruct_02114fcc_02038c74 data_02114fcc;
extern u16 data_02114fd4[];
extern u8 data_02115014[];
extern s16 data_020fe5b8[];
extern fx32 data_02107bc4;
extern u8 data_027e00a4[];
extern UnkStruct_027e011c_02038c74 data_027e011c;
extern void *data_0211399c;
extern void *data_021139a0;

void func_02038bb8(void);
void func_02038b74(void);
void func_02038bac(void);
void func_020ce360(void);
void func_020cfe70(void);
void func_020cfe80(void);
void func_020cfe20(void);
void func_020cfe10(void);
void func_020cfe90(void);
void func_020cfea0(void);
void func_020d6360(u32 mask, void (*fn)(void));
void func_020d649c(u32 mask);
void func_020cfa30(s32);
void func_020cfb2c(s32);
void func_020cf870(s32);
void func_020ce3d0(s32, s32, s32);
void func_020cfcac(s32);
void func_020cfd08(s32);
void func_020ce41c(s32);
void func_020cea6c(void);
void func_020cea5c(const u32 *);
void func_020cea18(s32, s32, s32, s32);
void func_020cea7c(s32, s32, s32, s32, s32);
void func_020ceb54(s32);
double func_020e6ab8(double, double);
void func_020ce828(const u8 *);
void func_020ce394(void);
fx32 func_020ce1a4(fx32, fx32);
void func_020cd588(fx32, fx32, fx32, fx32, fx32, fx32, void *);
s32 func_020d015c(void);
void func_020c0998(s32, s32);
s32 func_020d012c(void);
s32 func_020d016c(void);
s32 func_020d013c(void);
s32 func_020d017c(void);
void func_0203d9dc(s32, s32);
void func_0203f4f4(s32, s32);
void func_0203fe5c(s32, s32);
void func_0203e9a4(void);

#define REG_DISPCNT     (*(vu32 *)0x04000000)
#define REG_BG0CNT      (*(vu16 *)0x04000008)
#define REG_BG1CNT      (*(vu16 *)0x0400000a)
#define REG_BG2CNT      (*(vu16 *)0x0400000c)
#define REG_BG3CNT      (*(vu16 *)0x0400000e)
#define REG_BLDCNT      (*(vu16 *)0x04000050)
#define REG_DISP3DCNT   (*(vu16 *)0x04000060)
#define REG_IME         (*(vu16 *)0x04000208)
#define REG_POWCNT      (*(vu16 *)0x04000304)
#define REG_FOG_COLOR   (*(vu32 *)0x04000358)
#define REG_SWAP        (*(vu32 *)0x04000540)
#define REG_VIEWPORT    (*(vu32 *)0x04000580)
#define REG_DB_DISPCNT  (*(vu32 *)0x04001000)
#define REG_DB_BG0CNT   (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT   (*(vu16 *)0x0400100a)
#define REG_DB_BG2CNT   (*(vu16 *)0x0400100c)
#define REG_DB_BG3CNT   (*(vu16 *)0x0400100e)

#pragma thumb on

static inline u16 EnableIrq_02038c74(void)
{
    u16 prev = REG_IME;
    REG_IME = 1;
    return prev;
}

void func_02038c74(Obj_02038c74 *o)
{
    u32 fog[8];
    s32 i;
    u16 idx;

    func_020ce360();
    REG_DB_DISPCNT &= ~0x10000;
    data_02114fcc.f0 = 0;
    func_020cfe70();
    func_020cfe80();
    func_020cfe20();
    func_020cfe10();
    func_020cfe90();
    func_020cfea0();
    func_020d6360(1, func_02038bb8);
    func_020d649c(1);
    EnableIrq_02038c74();
    func_020cfa30(0xf);
    func_020cfb2c(0x10);
    func_020cf870(0x60);
    func_020ce3d0(1, 0, 1);
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | 0x1100;
    REG_BG0CNT = (u16)((REG_BG0CNT & ~3) | 2);
    REG_BG1CNT = (u16)((REG_BG1CNT & ~3) | 1);
    REG_BG2CNT = (u16)((REG_BG2CNT & ~3) | 3);
    REG_BG3CNT = (u16)((REG_BG3CNT & ~3) | 0);
    func_020cfcac(0x80);
    func_020cfd08(0x100);
    func_020ce41c(4);
    REG_DISP3DCNT = (u16)((REG_DISP3DCNT & ~0x3002) | 2);
    REG_DISP3DCNT = (u16)((REG_DISP3DCNT & ~0x3000) | 0x10);
    REG_DISP3DCNT = (u16)((REG_DISP3DCNT & ~0x3000) | 8);
    REG_DISP3DCNT &= (u16)~0x3020;
    REG_DISP3DCNT &= (u16)~0x3004;
    for (i = 0; i < 32; i++) {
        data_02114fd4[i] = (u16)((i << 0) | (i << 5) | (i << 10));
    }
    func_020cea6c();
    for (i = 0; i < 8; i++) {
        fog[i] = (u32)((i * 16) | ((i * 16 + 4) << 8) | ((i * 16 + 8) << 16) | ((i * 16 + 12) << 24));
    }
    func_020cea5c(fog);
    func_020cea18(1, 0, 4, 0x7d00);
    REG_FOG_COLOR = 0x001f7dea;
    func_020cea7c(0, 1, 0x7fff, 0x3f, 0);
    func_020ceb54(0);
    REG_VIEWPORT = 0xbfff0000;
    for (i = 0; i < 0x80; i++) {
        data_02115014[i] = (u8)(255.0f * (float)func_020e6ab8((float)i / 127.0f, 1.75));
    }
    func_020ce828(data_02115014);
    REG_POWCNT |= 0x8000;
    REG_BLDCNT = 0;
    REG_SWAP = 2;
    func_020ce394();
    REG_DB_DISPCNT |= 0x10000;
    o->f8 = func_020ce1a4(0x14000, 0x47);
    o->f24 = 0x1000;
    o->f28 = 0xfa0000;
    idx = (u16)(((s64)o->f8 * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
    func_020cd588(data_020fe5b8[(idx >> 4) * 2], data_020fe5b8[(idx >> 4) * 2 + 1], 0x1555, o->f24, o->f28, data_02107bc4, data_027e00a4);
    data_027e011c.f68 |= 1;
    data_0211399c = (void *)func_02038b74;
    data_021139a0 = (void *)func_02038bac;
    data_02114fcc.f4 = 0;
    func_020c0998(func_020d015c(), 1);
    func_0203d9dc(1, func_020d012c());
    func_0203d9dc(2, func_020d016c());
    func_0203f4f4(1, func_020d013c());
    func_0203f4f4(2, func_020d017c());
    func_0203fe5c(1, 1);
    func_0203fe5c(2, 1);
    func_0203e9a4();
    REG_DB_DISPCNT &= ~0x300010;
    REG_DB_DISPCNT &= ~0x60;
    REG_DB_BG0CNT = (u16)((REG_DB_BG0CNT & ~3) | 0);
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & ~3) | 2);
    REG_DB_BG2CNT = (u16)((REG_DB_BG2CNT & ~3) | 1);
    REG_DB_BG3CNT = (u16)((REG_DB_BG3CNT & ~3) | 3);
    REG_DB_BG0CNT &= (u16)~0x40;
    REG_DB_BG1CNT &= (u16)~0x40;
    REG_DB_BG2CNT &= (u16)~0x40;
    REG_DB_BG3CNT &= (u16)~0x40;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x1000;
    o->f18 = 0;
    o->f14 = 0;
}

#pragma thumb reset
