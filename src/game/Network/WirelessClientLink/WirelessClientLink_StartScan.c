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

void WirelessClientLink_OnScan(void);
u16 WM_GetAllowedChannel(void);
u16 WM_GetDispersionScanPeriod(void);
void MI_CpuFill8(void *dst, u8 val, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void MB_ReadMultiBootParentBssDesc(void *dst, u32 a, u32 b, s32 c, s32 d);
u32 WM_StartScanEx(void (*cb)(void), UnkParam_02046d10 *prm);

static inline UnkBoot_02046d10 *GetBoot(void) {
    return (UnkBoot_02046d10 *)0x02fffc40;
}

static inline u8 *GetParentBss(void) {
    return IsMultiBootChild() ? GetBoot()->bss : 0;
}

void WirelessClientLink_StartScan(UnkStruct_wlchild *p) {
    UnkParam_02046d10 prm;
    UnkTmp_02046d10 tmp;
    u8 *bss;
    u32 r;
    prm.buf = p->f31b0;
    prm.size = 0x400;
    prm.f6 = WM_GetAllowedChannel();
    prm.f8 = WM_GetDispersionScanPeriod();
    MI_CpuFill8(prm.f14, 0xff, 0x20);
    bss = GetParentBss();
    if (bss) {
        MI_CpuCopy8(bss + 4, prm.mac, 6);
        MB_ReadMultiBootParentBssDesc(&tmp, 0x160, 0x58, 0, 0);
        p->f3f10 = tmp.f48 + 1;
        p->f3f17 = 1;
    } else {
        MI_CpuFill8(prm.mac, 0xff, 6);
        p->f3f17 = 0;
    }
    prm.f10 = 1;
    prm.f12 = 0;
    prm.f34 = 0;
    p->f3f19 = 1;
    r = WM_StartScanEx(WirelessClientLink_OnScan, &prm);
    if (r != 2) {
        p->f3f19 = 0;
        LatchError(p, r);
        p->f10 = 9;
    }
}

#pragma thumb reset
