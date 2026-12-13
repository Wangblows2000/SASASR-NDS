#include <nitro/types.h>
#include <w55/wlerr.h>

#pragma thumb on

typedef struct {
    u32 buf;
    u16 size;
    u16 f6;
    u16 f8;
    u8 mac[6];
    u16 f10;
    u16 f12;
    u8 f14[0x20];
    u16 f34;
    u8 pad36[0x44 - 0x36];
} UnkParam_02046d10;

typedef struct {
    u8 pad0[0x48];
    u16 f48;
    u8 pad4a[0xc0 - 0x4a];
} UnkTmp_02046d10;

typedef struct {
    u16 type;
    u8 bss[0xc0];
} UnkBoot_02046d10;

void func_02046e34(void);
u16 func_020de874(void);
u16 func_020de938(void);
void func_020d5174(void *dst, u8 val, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);
void func_020d1fa8(void *dst, u32 a, u32 b, s32 c, s32 d);
u32 func_020ded24(void (*cb)(void), UnkParam_02046d10 *prm);

static inline UnkBoot_02046d10 *GetBoot(void) {
    return (UnkBoot_02046d10 *)0x02fffc40;
}

static inline u8 *GetParentBss(void) {
    return IsMultiBootChild() ? GetBoot()->bss : 0;
}

void func_02046d10(UnkStruct_wlchild *p) {
    UnkParam_02046d10 prm;
    UnkTmp_02046d10 tmp;
    u8 *bss;
    u32 r;
    prm.buf = p->f31b0;
    prm.size = 0x400;
    prm.f6 = func_020de874();
    prm.f8 = func_020de938();
    func_020d5174(prm.f14, 0xff, 0x20);
    bss = GetParentBss();
    if (bss) {
        func_020d5208(bss + 4, prm.mac, 6);
        func_020d1fa8(&tmp, 0x160, 0x58, 0, 0);
        p->f3f10 = tmp.f48 + 1;
        p->f3f17 = 1;
    } else {
        func_020d5174(prm.mac, 0xff, 6);
        p->f3f17 = 0;
    }
    prm.f10 = 1;
    prm.f12 = 0;
    prm.f34 = 0;
    p->f3f19 = 1;
    r = func_020ded24(func_02046e34, &prm);
    if (r != 2) {
        p->f3f19 = 0;
        LatchError(p, r);
        p->f10 = 9;
    }
}

#pragma thumb reset
