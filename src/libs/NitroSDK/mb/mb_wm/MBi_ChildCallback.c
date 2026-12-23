#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on
#pragma opt_rotateloops off
#pragma opt_common_subs off
#pragma opt_propagation off

typedef struct {
    u32 b[0x20];
} Gi_020d3688;

typedef struct {
    u16 f0;
    u16 f2;
    u8 bssid[6];        /* 0x04 */
    u8 pad0a[0x2c];
    u16 f36;
    u8 pad38[4];
    u16 f3c;
    u16 f3e;
    u32 f40[1];         /* 0x40 */
    u32 f44;
    u8 f48[2];
    u8 f4a;
    u8 f4b;
} Bss_020d3688;

typedef struct {
    u16 apiid;          /* 0x00 */
    u16 errcode;        /* 0x02 */
    u16 f4;             /* 0x04 */
    u16 f6;
    u16 f8;             /* 0x08 */
    u16 fa;             /* 0x0a */
    u16 fc;
    u16 fe;             /* 0x0e */
    Bss_020d3688 *bss[16]; /* 0x10 */
    u16 f50[16];        /* 0x50 */
} Arg_020d3688;

typedef void (*Cb_020d3688)(s32 type, void *arg);

typedef struct {
    u8 raw[0xc0];       /* 0x00 */
    u8 padc0[0xa];
    u8 bssid[6];        /* 0xca */
    u16 fd0;
    u16 fd2;
    u8 padd4[0x22];
    u16 ff6;
    Gi_020d3688 ff8;    /* 0xf8 */
    u8 pad178[8];
} Ent_020d3688;

typedef struct {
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
    Ent_020d3688 ent[16]; /* 0x600 */
} Work_020d3688;

typedef struct {
    u8 pad0[4];
    u16 f4;
    u16 f6;
    u16 f8;
    u8 fa[6];
    u16 f10;
    u16 f12;
} Scan_020d3688;

typedef struct {
    u16 h0;
    u16 h2;
    u16 h4;
    u16 h6;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
} Cfg_020d3688;

extern Scan_020d3688 sScanParam_mb_wm;
extern Cfg_020d3688 sWmParam_mb_wm;

#define WK ((Work_020d3688 *)sWork_mb_wm.work)
#define WK2 (*(Work_020d3688 *volatile *)&sWork_mb_wm.work)

BOOL MBi_IsMultiBootParent(Bss_020d3688 *p);
BOOL MBi_SetNextScanChannel(Scan_020d3688 *p);
BOOL MBi_IsSendEnabled(void);
void MBi_CommEnd(Arg_020d3688 *arg);
void MBi_ChildPortCallback(void *arg);
s32 MB_EndCore(void);
void MBi_CheckWmErrcode(s32 id, s32 result);
void MIi_DmaCopy16(u32 ch, const void *src, void *dest, u32 size, BOOL flag);
void MIi_CpuCopy16(const void *src, void *dst, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void DC_InvalidateRange(void *p, u32 n);
void OS_Terminate(void);
s32 WM_SetPortCallback(s32 port, void (*cb)(void *), void *arg);
s32 WM_End(void (*cb)(Arg_020d3688 *));
s32 WM_StartScanEx(void (*cb)(Arg_020d3688 *), Scan_020d3688 *p);
s32 WM_StartConnectEx(void (*cb)(Arg_020d3688 *), const u32 *info, s32 a, s32 b, u16 c);
s32 WM_StartMPEx(void (*cb)(Arg_020d3688 *), void *a, u16 b, u8 *c, u16 d, u16 e, s32 f, s32 g, s32 h, s32 i, s32 j);
s32 WM_SetLifeTime(void (*cb)(Arg_020d3688 *), u16 a, u16 b, u16 c, u16 d);

void MBi_ChildCallback(Arg_020d3688 *arg);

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
    MIi_DmaCopy16(ch, src, dst, size, TRUE);
}

static inline s32 Connect_020d3688(void (*cb)(Arg_020d3688 *), const u32 *info, s32 a) {
    return WM_StartConnectEx(cb, info, a, 1, 0);
}

static inline void Rescan_020d3688(Work_020d3688 *w) {
    if (w->f5e4 != 0) {
        if (w->f5e8 != 0 && !MBi_SetNextScanChannel(&sScanParam_mb_wm)) {
            MB_EndCore();
        }
        MBi_CheckWmErrcode(0x26, WM_StartScanEx(MBi_ChildCallback, &sScanParam_mb_wm));
    }
}

void MBi_ChildCallback(Arg_020d3688 *arg) {
    Work_020d3688 *w = WK;
    switch (arg->apiid) {
    case 0:
        if (arg->errcode != 0) {
            w->cb(0x100, arg);
        } else {
            w->cb(0x15, arg);
            MBi_CheckWmErrcode(0x1d, WM_SetLifeTime(MBi_ChildCallback, sWmParam_mb_wm.h4, sWmParam_mb_wm.h2, sWmParam_mb_wm.h6, sWmParam_mb_wm.h0));
        }
        break;
    case 0x1d:
        if (arg->errcode != 0) {
            w->cb(0x100, arg);
            break;
        }
        if (sScanParam_mb_wm.f6 == 0)
            sScanParam_mb_wm.f6 = 1;
        if (sScanParam_mb_wm.f8 == 0)
            sScanParam_mb_wm.f8 = 200;
        sScanParam_mb_wm.fa[0] = 0xff;
        sScanParam_mb_wm.fa[1] = 0xff;
        sScanParam_mb_wm.fa[2] = 0xff;
        sScanParam_mb_wm.fa[3] = 0xff;
        sScanParam_mb_wm.fa[4] = 0xff;
        sScanParam_mb_wm.fa[5] = 0xff;
        sScanParam_mb_wm.f10 = 1;
        sScanParam_mb_wm.f12 = 0;
        w->f5e4 = 1;
        w->f5e8 = 1;
        MBi_CheckWmErrcode(0x26, WM_StartScanEx(MBi_ChildCallback, &sScanParam_mb_wm));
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
                Ent_020d3688 *tab = w->ent;
                s32 j;
                if (!Valid_020d3688(bss) || !MBi_IsMultiBootParent(bss)) {
                    n++;
                    continue;
                }
                if (sWork_mb_wm.pad8 == 1 &&
                    (bss->f44 & sWmParam_mb_wm.f14) == (sWmParam_mb_wm.f10 & sWmParam_mb_wm.f14)) {
                    n++;
                    continue;
                }
                for (j = 0; j < *(volatile u16 *)&w->f5e0; j++) {
                    if (Same_020d3688(bss->bssid, tab[j].bssid)) {
                        tab[j].ff6 = bss->f3c;
                        tab[j].ff8 = *(Gi_020d3688 *)bss->f40;
                        DC_InvalidateRange(w->ent[j].raw, 0xc0);
                        Dma_020d3688(sWork_mb_wm.h0, bss, w->ent[j].raw, 0xc0);
                        w->f5ec = j;
                        w->cb(4, &arg->f50[i]);
                        goto done;
                    }
                }
                if (j < 16) {
                    w->f5e0 = j + 1;
                    MI_CpuCopy8(bss->bssid, tab[j].bssid, 6);
                    tab[j].fd0 = bss->f36;
                    tab[j].fd2 = arg->f50[i];
                    MIi_CpuCopy16(bss->f40, &tab[j].ff8, 0x80);
                    DC_InvalidateRange(w->ent[j].raw, 0xc0);
                    Dma_020d3688(sWork_mb_wm.h0, bss, w->ent[j].raw, 0xc0);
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
        MBi_CheckWmErrcode(0xc, Connect_020d3688(MBi_ChildCallback, w->f520, 0));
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
            if (WM_SetPortCallback(1, MBi_ChildPortCallback, NULL) == 0) {
                BOOL flag = FALSE;
                if (w->f52c == 0)
                    flag = TRUE;
                MBi_CheckWmErrcode(0xe, WM_StartMPEx(MBi_ChildCallback, w->f504, w->f51a, w->f40, w->f518,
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
        if (WK->f526 == 0)
            w->cb(0x19, NULL);
        break;
    case 1:
        if (arg->errcode != 0) {
            w->f526 = 0;
            w->cb(0x100, arg);
            break;
        }
        WK2->f52a = 0;
        WK->f528 = 0;
        MBi_CheckWmErrcode(2, WM_End(MBi_ChildCallback));
        break;
    case 2:
        if (arg->errcode != 0) {
            w->f526 = 0;
            w->cb(0x100, arg);
            break;
        }
        MBi_CommEnd(arg);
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
