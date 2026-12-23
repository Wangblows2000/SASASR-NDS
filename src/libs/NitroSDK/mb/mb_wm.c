#include <nitro/types.h>
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/DWC/ac/ac_error.h"
#include "libs/NitroSDK/mb/mb_gameinfo.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/wm/wm_etc.h"
#include "libs/NitroSDK/wm/wm_mp.h"
#include "libs/NitroSDK/wm/wm_standard.h"
#include "libs/NitroSDK/wm/wm_sync.h"

typedef struct Arg32_020d3150 Arg32_020d3150;
typedef struct Scan_020d3688 Scan_020d3688;
typedef struct UnkStruct_021295f0 UnkStruct_021295f0;
typedef struct Work_020d3688 Work_020d3688;
typedef struct X_020d3150 X_020d3150;

typedef void (*Cb_020d3688)(s32 type, void *arg);

struct Work_020d3688 {
    u8 pad0[0x40];
    u8 f40[0x4c4];
    void *f504;
    u8 pad508[4];
    u8 f50c;
    u8 pad50d[0xb];
    u16 f518;
    u16 f51a;
    Cb_020d3688 cb;     /* 0x51c */
    const u32 *f520;
    u16 f524;
    u16 f526;
    u16 f528;
    u16 f52a;
    u16 f52c;
    u8 pad52e[0xb2];
    u16 f5e0;
    u16 f5e2;
    s32 f5e4;
    s32 f5e8;
    s32 f5ec;
    u8 pad5f0[0x10];
    MBParentInfo ent[16]; /* 0x600 */
};

struct Scan_020d3688 {
    u8 pad0[4];
    u16 f4;
    u16 f6;
    u16 f8;
    u8 fa[6];
    u16 f10;
    u16 f12;
};

struct UnkStruct_021295f0 { u32 pad[3]; u8 *p; };

typedef void (*Cb_020d3150)(s32 type, void *arg);

struct X_020d3150 {
    u8 pad0[0x14e8];
    s32 f14e8[15];
};

struct Arg32_020d3150 {
    u8 pad0[0x4];
    u32 f4;
};

#pragma thumb on

BOOL MBi_SetNextScanChannel(WMScanExParam *p) {
    u16 mask = ((u16 (*)(void))WM_GetAllowedChannel)();
    u16 n;
    u16 bit;
    u16 cur;
    if (mask == 0) {
        return FALSE;
    }
    cur = p->channelList;
    n = 0;
    bit = cur;
    for (; n < 16;) {
        if ((mask & bit) && cur != bit) {
            p->channelList = bit;
            break;
        }
        n++;
        bit = (bit == 0) ? 1 : (bit << 1);
    }
    return TRUE;
}

BOOL MBi_IsSendEnabled(void) {
    BOOL f[3];
    f[0] = FALSE;
    f[1] = FALSE;
    f[2] = FALSE;
    if (*(u16 *)((*(UnkStruct_021295f0 *)&sWork_mb_wm).p + 0x528) == 1 && (*(UnkStruct_021295f0 *)&sWork_mb_wm).p[0x50c] == 0)
        f[2] = TRUE;
    if (f[2] && *(u16 *)((*(UnkStruct_021295f0 *)&sWork_mb_wm).p + 0x526) == 0)
        f[1] = TRUE;
    if (f[1] && *(u16 *)((*(UnkStruct_021295f0 *)&sWork_mb_wm).p + 0x52a) != 0)
        f[0] = TRUE;
    return f[0];
}

void MBi_StartParentSetup(void) {
    s32 t0 = WM_SetIndCallback((u32)MBi_ParentCallback);
    ((s32 (*)())MBi_CheckWmErrcode)(0x80, t0);
    s32 t1 = WM_SetLifeTime((void *)(u32)MBi_ParentCallback, *(u16 *)((u8 *)sWmParam_mb_wm + 0x4), *(u16 *)((u8 *)sWmParam_mb_wm + 0x2), *(u16 *)((u8 *)sWmParam_mb_wm + 0x6), *(u16 *)sWmParam_mb_wm);
    ((s32 (*)())MBi_CheckWmErrcode)(0x1d, t1);
}

void MBi_CommEnd(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_mb_wm) + 0xc) + 0x50d) = 0;
    *(u16 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_mb_wm) + 0x10) + 0x1316) = 0;
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_mb_wm) + 0xc) + 0x51c);
    if (t0 != 0) {
        ((s32 (*)())t0)(0x11, p0, t0, ((u8 *)&sWork_mb_wm));
    }
}

#define WK ((*(MbCtx_w48 *)&sWork_mb_wm).work)
#define WK2 (*(u8 * volatile *)&(*(MbCtx_w48 *)&sWork_mb_wm).work)
#define WU16(o) (*(u16 *)(WK + (o)))
#define WCB (*(Cb_020d3150 *)(WK + 0x51c))
#define XS32(o) (*(s32 *)((*(MbCtx_w48 *)&sWork_mb_wm).p10 + (o)))

void MBi_ParentCallback(Arg_020d3150 *arg) {
    switch (arg->apiid) {
    case 0:
        if (arg->errcode != 0) {
            WCB(0x100, arg);
        } else {
            MBi_StartParentSetup();
        }
        break;
    case 0x1d:
        if (arg->errcode != 0) {
            WCB(0x100, arg);
        } else {
            ((void (*)(s32, s32))MBi_CheckWmErrcode)(7, WM_SetParentParameter((u32)MBi_ParentCallback, (WMParentParam *)WK));
        }
        break;
    case 7:
        WCB(0x15, arg);
        ((void (*)(s32, s32))MBi_CheckWmErrcode)(0x19, WM_SetBeaconIndication((s32)MBi_ParentCallback, 1));
        break;
    case 0x19:
        if (WU16(0x526) == 0) {
            if (arg->errcode != 0) {
                WCB(0x100, arg);
            } else {
                ((void (*)(s32, s32))MBi_CheckWmErrcode)(8, WMi_StartParentEx(MBi_ParentCallback, *(u32 *)(sWmParam_mb_wm + 8)));
            }
        } else {
            if (arg->errcode != 0) {
                WU16(0x526) = 0;
                WCB(0x100, arg);
            } else {
                MBi_CommEnd((s32)arg);
            }
        }
        break;
    case 8:
        if (arg->errcode != 0) {
            WCB(0x100, arg);
            break;
        }
        switch (arg->f8) {
        case 0:
            WU16(0x52a) = 0;
            WU16(0x528) = 0;
            break;
        case 7:
            if (WU16(0x526) == 1)
                break;
            WU16(0x52a) |= (u16)(1 << arg->f10);
            WCB(0, arg);
            if (WU16(0x528) == 0 && XS32(0x131c) == 0) {
                u32 flag;
                u8 *w;
                XS32(0x131c) = 1;
                flag = 1;
                if (WU16(0x52c) != 0)
                    flag = 0;
                w = WK2;
                ((void (*)(s32, s32))MBi_CheckWmErrcode)(0xe, WM_StartMPEx(MBi_ParentCallback, (u16 *)*(u32 *)(w + 0x504), *(u16 *)(w + 0x51a), (u16 *)(w + 0x40),
                                                 *(u16 *)(w + 0x518), (u16)flag, 0, 0, 0, 1, 1));
            } else if (MBi_IsSendEnabled()) {
                WCB(0x19, NULL);
            }
            break;
        case 9:
            WU16(0x52a) &= (u16)~(1 << arg->f10);
            WCB(1, arg);
            break;
        case 2:
            if (WU16(0x526) == 1)
                break;
            WCB(0x1c, arg);
            break;
        case 0x1a:
            break;
        default:
            WCB(0x100, arg);
            break;
        }
        break;
    case 0xe:
        XS32(0x131c) = 0;
        switch (arg->f4) {
        case 0xa:
            WU16(0x528) = 1;
            if (WU16(0x526) == 0)
                WCB(0x19, NULL);
            break;
        case 0xb:
            WCB(3, (void *)((Arg32_020d3150 *)((u8 *)arg + 4))->f4);
            break;
        default:
            WCB(0x100, arg);
            break;
        }
        break;
    case 0xf:
        if (XS32(0x74c8) != 0) {
            u32 i;
            u32 n = 0;
            for (i = 0; i < 15; i++) {
                if (((X_020d3150 *)(*(MbCtx_w48 *)&sWork_mb_wm).p10)->f14e8[i] != 0) {
                    n++;
                    if (n >= 2)
                        break;
                }
            }
            if (n == 1)
                OS_SpinWaitSysCycles(0x1964);
        }
        WK[0x50c] = 0;
        if (arg->errcode == 0) {
            WCB(2, arg);
            if (WU16(0x526) == 0)
                WCB(0x19, NULL);
        } else if (arg->errcode == 0xa) {
            WCB(0x2a, arg);
        } else {
            WCB(0x13, arg);
            if (WU16(0x526) == 0)
                WCB(0x19, NULL);
        }
        break;
    case 1:
        if (XS32(0x1320) == 0) {
            if (arg->errcode != 0) {
                WU16(0x526) = 0;
                WCB(0x100, arg);
            } else {
                WU16(0x52a) = 0;
                WU16(0x528) = 0;
                ((void (*)(s32, s32))MBi_CheckWmErrcode)(2, WM_End((s32)MBi_ParentCallback));
            }
        } else {
            WM_SetPortCallback(1, 0, 0);
            WM_SetIndCallback(0);
            if (arg->errcode != 0) {
                WU16(0x526) = 0;
                WCB(0x100, arg);
            } else {
                ((void (*)(s32, s32))MBi_CheckWmErrcode)(0x19, WM_SetBeaconIndication((s32)MBi_ParentCallback, 0));
            }
        }
        break;
    case 2:
        if (arg->errcode != 0) {
            WU16(0x526) = 0;
            WCB(0x100, arg);
        } else {
            MBi_CommEnd((s32)arg);
        }
        break;
    case 0xd:
        if (arg->errcode == 0)
            WU16(0x52a) &= (u16)~arg->fa;
        break;
    case 0x80:
        switch (arg->f4) {
        case 0x10:
            WCB(0x1d, arg);
            break;
        case 0x11:
            WCB(0x1f, arg);
            break;
        case 0x12:
            WCB(0x20, arg);
            break;
        case 0x13:
            WCB(0x21, arg);
            break;
        case 0x14:
            break;
        case 0x15:
            break;
        case 0x16:
            OS_Terminate();
            break;
        case 0x17:
            break;
        }
        break;
    default:
        WCB(0x100, arg);
        break;
    }
}

void MBi_ChildPortCallback(UnkStruct_020d3644 *p) {
    if (p->result == 0) {
        switch (p->state) {
        case 7:
            break;
        case 9:
            break;
        case 0x15:
            (*(MbCb_w48 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x51c))(9, p);
            break;
        case 0x19:
            break;
        case 0x1a:
            break;
        }
    }
}

#pragma opt_rotateloops off
#pragma opt_common_subs off
#pragma opt_propagation off

#define WK_MBi_ChildCallback ((Work_020d3688 *)(*(MbCtx_w48 *)&sWork_mb_wm).work)
#define WK2_MBi_ChildCallback (*(Work_020d3688 *volatile *)&(*(MbCtx_w48 *)&sWork_mb_wm).work)

static inline BOOL Valid_020d3688(Bss_020d3688 *p) {
    BOOL f0, f1, f2, f3;
    u16 n;
    f3 = FALSE;
    f2 = FALSE;
    f1 = FALSE;
    f0 = FALSE;
    n = p->f3c;
    if (n >= 0x10 && n <= 0x80)
        f0 = TRUE;
    if (f0 && n == p->f4a + 0x10)
        f1 = TRUE;
    if (f1 && *(u16 *)p->f40 == 1)
        f2 = TRUE;
    if (f2 && p->f0 == ((u32)(p->f3c + 1) + 0x40) / 2)
        f3 = TRUE;
    return f3;
}

static inline BOOL Same_020d3688(u8 *a, u8 *b) {
    BOOL f0, f1, f2, f3, f4;
    f4 = FALSE;
    f3 = FALSE;
    f2 = FALSE;
    f0 = FALSE;
    f1 = FALSE;
    if (a[0] == b[0] && a[1] == b[1])
        f0 = TRUE;
    if (f0 && a[2] == b[2])
        f1 = TRUE;
    if (f1 && a[3] == b[3])
        f2 = TRUE;
    if (f2 && a[4] == b[4])
        f3 = TRUE;
    if (f3 && a[5] == b[5])
        f4 = TRUE;
    return f4;
}

static inline void Dma_020d3688(u32 ch, const void *src, void *dst, u32 size) {
    MIi_DmaCopy16(ch, (u32)src, (u32)dst, size, TRUE);
}

static inline s32 Connect_020d3688(void (*cb)(Arg_020d3688 *), const u32 *info, s32 a) {
    return WM_StartConnectEx(cb, (u16 *)info, (void *)a, 1, 0);
}

static inline void Rescan_020d3688(Work_020d3688 *w) {
    if (w->f5e4 != 0) {
        if (w->f5e8 != 0 && !MBi_SetNextScanChannel((WMScanExParam *)&(*(Scan_020d3688 *)sScanParam_mb_wm))) {
            MB_EndCore();
        }
        ((void (*)(s32, s32))MBi_CheckWmErrcode)(0x26, ((s32 (*)(void (*)(Arg_020d3688 *), Scan_020d3688 *))WM_StartScanEx)(MBi_ChildCallback, &(*(Scan_020d3688 *)sScanParam_mb_wm)));
    }
}

void MBi_ChildCallback(Arg_020d3688 *arg) {
    Work_020d3688 *w = WK_MBi_ChildCallback;
    switch (arg->apiid) {
    case 0:
        if (arg->errcode != 0) {
            w->cb(0x100, arg);
        } else {
            w->cb(0x15, arg);
            ((void (*)(s32, s32))MBi_CheckWmErrcode)(0x1d, WM_SetLifeTime(MBi_ChildCallback, (*(MBWmParam *)sWmParam_mb_wm).tableNumber, (*(MBWmParam *)sWmParam_mb_wm).camLifeTime, (*(MBWmParam *)sWmParam_mb_wm).frameLifeTime, (*(MBWmParam *)sWmParam_mb_wm).mpLifeTime));
        }
        break;
    case 0x1d:
        if (arg->errcode != 0) {
            w->cb(0x100, arg);
            break;
        }
        if ((*(Scan_020d3688 *)sScanParam_mb_wm).f6 == 0)
            (*(Scan_020d3688 *)sScanParam_mb_wm).f6 = 1;
        if ((*(Scan_020d3688 *)sScanParam_mb_wm).f8 == 0)
            (*(Scan_020d3688 *)sScanParam_mb_wm).f8 = 200;
        (*(Scan_020d3688 *)sScanParam_mb_wm).fa[0] = 0xff;
        (*(Scan_020d3688 *)sScanParam_mb_wm).fa[1] = 0xff;
        (*(Scan_020d3688 *)sScanParam_mb_wm).fa[2] = 0xff;
        (*(Scan_020d3688 *)sScanParam_mb_wm).fa[3] = 0xff;
        (*(Scan_020d3688 *)sScanParam_mb_wm).fa[4] = 0xff;
        (*(Scan_020d3688 *)sScanParam_mb_wm).fa[5] = 0xff;
        (*(Scan_020d3688 *)sScanParam_mb_wm).f10 = 1;
        (*(Scan_020d3688 *)sScanParam_mb_wm).f12 = 0;
        w->f5e4 = 1;
        w->f5e8 = 1;
        ((void (*)(s32, s32))MBi_CheckWmErrcode)(0x26, ((s32 (*)(void (*)(Arg_020d3688 *), Scan_020d3688 *))WM_StartScanEx)(MBi_ChildCallback, &(*(Scan_020d3688 *)sScanParam_mb_wm)));
        break;
    case 0x26:
        if (arg->errcode != 0) {
            w->cb(0x100, arg);
            break;
        }
        switch (arg->f8) {
        case 3:
            break;
        case 5: {
            u8 i;
            u8 n = 0;
            for (i = 0; i < arg->fe; i++) {
                Bss_020d3688 *bss = arg->bss[i];
                MBParentInfo *tab = w->ent;
                s32 j;
                if (!Valid_020d3688(bss) || !MBi_IsMultiBootParent((u8 *)bss)) {
                    n++;
                    continue;
                }
                if ((*(MbCtx_w48 *)&sWork_mb_wm).pad8 == 1 &&
                    (bss->f44 & (*(MBWmParam *)sWmParam_mb_wm).ggidFilterMask) == ((*(MBWmParam *)sWmParam_mb_wm).ggidFilterValue & (*(MBWmParam *)sWmParam_mb_wm).ggidFilterMask)) {
                    n++;
                    continue;
                }
                for (j = 0; j < *(volatile u16 *)&w->f5e0; j++) {
                    if (Same_020d3688(bss->bssid, tab[j].bssid)) {
                        tab[j].gameInfoLength = bss->f3c;
                        tab[j].gameInfo = *(WMGameInfo *)bss->f40;
                        DC_InvalidateRange(((u8 *)&w->ent[j].bssDesc), 0xc0);
                        Dma_020d3688((*(MbCtx_w48 *)&sWork_mb_wm).h0, bss, ((u8 *)&w->ent[j].bssDesc), 0xc0);
                        w->f5ec = j;
                        w->cb(4, &arg->f50[i]);
                        goto done;
                    }
                }
                if (j < 16) {
                    w->f5e0 = j + 1;
                    MI_CpuCopy8(bss->bssid, tab[j].bssid, 6);
                    tab[j].channel = bss->f36;
                    tab[j].linkLevel = arg->f50[i];
                    MIi_CpuCopy16(bss->f40, &tab[j].gameInfo, 0x80);
                    DC_InvalidateRange(((u8 *)&w->ent[j].bssDesc), 0xc0);
                    Dma_020d3688((*(MbCtx_w48 *)&sWork_mb_wm).h0, bss, ((u8 *)&w->ent[j].bssDesc), 0xc0);
                    w->f5ec = j;
                    w->cb(4, &arg->f50[i]);
                    goto done;
                }
            }
            if (arg->fe == n) {
                w->cb(5, arg);
            }
        done:
            Rescan_020d3688(w);
            break;
        }
        case 4:
            w->cb(5, arg);
            Rescan_020d3688(w);
            break;
        default:
            w->cb(0x100, arg);
            break;
        }
        break;
    case 0xb:
        if (arg->errcode != 0) {
            w->cb(0x100, arg);
            break;
        }
        ((void (*)(s32, s32))MBi_CheckWmErrcode)(0xc, Connect_020d3688(MBi_ChildCallback, w->f520, 0));
        break;
    case 0xc:
        if (arg->errcode != 0) {
            w->f5e0 = 0;
            w->cb(0xb, arg);
            break;
        }
        switch (arg->f8) {
        case 6:
            w->f52a = 0;
            w->f528 = 1;
            break;
        case 7:
            w->f5e2 = arg->fa;
            w->cb(6, arg);
            w->f52a = 1;
            if (WM_SetPortCallback(1, ((void (*)(void *))MBi_ChildPortCallback), (u32)NULL) == 0) {
                BOOL flag = FALSE;
                if (w->f52c == 0)
                    flag = TRUE;
                ((void (*)(s32, s32))MBi_CheckWmErrcode)(0xe, WM_StartMPEx(MBi_ChildCallback, w->f504, w->f51a, (u16 *)w->f40, w->f518,
                                                 flag, 0, 0, 0, 1, 1));
            }
            break;
        case 9:
            w->cb(0xa, arg);
            w->f52a = 0;
            w->f528 = 0;
            break;
        case 0x1a:
            break;
        default:
            w->cb(0x100, arg);
            break;
        }
        break;
    case 0xe:
        switch (arg->f4) {
        case 0xa:
            w->f528 = 1;
            if (MBi_IsSendEnabled())
                w->cb(0x19, NULL);
            break;
        case 0xc:
            break;
        case 0xd:
            break;
        default:
            w->cb(0x100, arg);
            break;
        }
        break;
    case 0xf:
        w->f50c = 0;
        if (arg->errcode == 0) {
            w->cb(8, arg);
        } else if (arg->errcode == 9) {
            w->cb(0x29, arg);
        } else {
            w->cb(0x12, arg);
        }
        if (WK_MBi_ChildCallback->f526 == 0)
            w->cb(0x19, NULL);
        break;
    case 1:
        if (arg->errcode != 0) {
            w->f526 = 0;
            w->cb(0x100, arg);
            break;
        }
        WK2_MBi_ChildCallback->f52a = 0;
        WK_MBi_ChildCallback->f528 = 0;
        ((void (*)(s32, s32))MBi_CheckWmErrcode)(2, WM_End((s32)MBi_ChildCallback));
        break;
    case 2:
        if (arg->errcode != 0) {
            w->f526 = 0;
            w->cb(0x100, arg);
            break;
        }
        MBi_CommEnd((s32)arg);
        break;
    case 0x15:
        if (MBi_IsSendEnabled())
            w->cb(0x19, NULL);
        break;
    case 0x80:
        switch (arg->f4) {
        case 0x16:
            OS_Terminate();
            break;
        case 0x17:
            break;
        }
        break;
    default:
        w->cb(0x100, arg);
        break;
    }
}

#pragma thumb reset
#pragma opt_rotateloops reset
#pragma opt_common_subs reset
#pragma opt_propagation reset

#pragma thumb on

u32 MBi_GetBeaconPeriodDispersion(void) {
    u8 mac[6];
    u32 sum;
    s32 i;
    OS_GetMacAddress((s32)mac);
    i = 0;
    sum = 0;
    for (; i < 6; i++) {
        sum += mac[i];
    }
    sum += *(u32 *)0x02fffc3c;
    return (sum * 7) % 20;
}

#pragma thumb reset

