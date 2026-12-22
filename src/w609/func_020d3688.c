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

extern Scan_020d3688 data_02129620;
extern Cfg_020d3688 data_02113c58;

#define WK ((Work_020d3688 *)data_021295f0.work)
#define WK2 (*(Work_020d3688 *volatile *)&data_021295f0.work)

BOOL func_020d2fc4(Bss_020d3688 *p);
BOOL func_020d3050(Scan_020d3688 *p);
BOOL func_020d3094(void);
void func_020d3120(Arg_020d3688 *arg);
void func_020d3644(void *arg);
s32 func_020d41e0(void);
void func_020d44fc(s32 id, s32 result);
void func_020d4b04(u32 ch, const void *src, void *dest, u32 size, BOOL flag);
void func_020d5058(const void *src, void *dst, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);
void func_020d74f4(void *p, u32 n);
void func_020d86f4(void);
s32 func_020de654(s32 port, void (*cb)(void *), void *arg);
s32 func_020debc8(void (*cb)(Arg_020d3688 *));
s32 func_020ded24(void (*cb)(Arg_020d3688 *), Scan_020d3688 *p);
s32 func_020dee20(void (*cb)(Arg_020d3688 *), const u32 *info, s32 a, s32 b, u16 c);
s32 func_020df084(void (*cb)(Arg_020d3688 *), void *a, u16 b, u8 *c, u16 d, u16 e, s32 f, s32 g, s32 h, s32 i, s32 j);
s32 func_020dfd64(void (*cb)(Arg_020d3688 *), u16 a, u16 b, u16 c, u16 d);

void func_020d3688(Arg_020d3688 *arg);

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
    func_020d4b04(ch, src, dst, size, TRUE);
}

static inline s32 Connect_020d3688(void (*cb)(Arg_020d3688 *), const u32 *info, s32 a) {
    return func_020dee20(cb, info, a, 1, 0);
}

static inline void Rescan_020d3688(Work_020d3688 *w) {
    if (w->f5e4 != 0) {
        if (w->f5e8 != 0 && !func_020d3050(&data_02129620)) {
            func_020d41e0();
        }
        func_020d44fc(0x26, func_020ded24(func_020d3688, &data_02129620));
    }
}

void func_020d3688(Arg_020d3688 *arg) {
    Work_020d3688 *w = WK;
    switch (arg->apiid) {
    case 0:
        if (arg->errcode != 0) {
            w->cb(0x100, arg);
        } else {
            w->cb(0x15, arg);
            func_020d44fc(0x1d, func_020dfd64(func_020d3688, data_02113c58.h4, data_02113c58.h2, data_02113c58.h6, data_02113c58.h0));
        }
        break;
    case 0x1d:
        if (arg->errcode != 0) {
            w->cb(0x100, arg);
            break;
        }
        if (data_02129620.f6 == 0)
            data_02129620.f6 = 1;
        if (data_02129620.f8 == 0)
            data_02129620.f8 = 200;
        data_02129620.fa[0] = 0xff;
        data_02129620.fa[1] = 0xff;
        data_02129620.fa[2] = 0xff;
        data_02129620.fa[3] = 0xff;
        data_02129620.fa[4] = 0xff;
        data_02129620.fa[5] = 0xff;
        data_02129620.f10 = 1;
        data_02129620.f12 = 0;
        w->f5e4 = 1;
        w->f5e8 = 1;
        func_020d44fc(0x26, func_020ded24(func_020d3688, &data_02129620));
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
                if (!Valid_020d3688(bss) || !func_020d2fc4(bss)) {
                    n++;
                    continue;
                }
                if (data_021295f0.pad8 == 1 &&
                    (bss->f44 & data_02113c58.f14) == (data_02113c58.f10 & data_02113c58.f14)) {
                    n++;
                    continue;
                }
                for (j = 0; j < *(volatile u16 *)&w->f5e0; j++) {
                    if (Same_020d3688(bss->bssid, tab[j].bssid)) {
                        tab[j].ff6 = bss->f3c;
                        tab[j].ff8 = *(Gi_020d3688 *)bss->f40;
                        func_020d74f4(w->ent[j].raw, 0xc0);
                        Dma_020d3688(data_021295f0.h0, bss, w->ent[j].raw, 0xc0);
                        w->f5ec = j;
                        w->cb(4, &arg->f50[i]);
                        goto done;
                    }
                }
                if (j < 16) {
                    w->f5e0 = j + 1;
                    func_020d5208(bss->bssid, tab[j].bssid, 6);
                    tab[j].fd0 = bss->f36;
                    tab[j].fd2 = arg->f50[i];
                    func_020d5058(bss->f40, &tab[j].ff8, 0x80);
                    func_020d74f4(w->ent[j].raw, 0xc0);
                    Dma_020d3688(data_021295f0.h0, bss, w->ent[j].raw, 0xc0);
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
        func_020d44fc(0xc, Connect_020d3688(func_020d3688, w->f520, 0));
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
            if (func_020de654(1, func_020d3644, NULL) == 0) {
                BOOL flag = FALSE;
                if (w->f52c == 0)
                    flag = TRUE;
                func_020d44fc(0xe, func_020df084(func_020d3688, w->f504, w->f51a, w->f40, w->f518,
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
            if (func_020d3094())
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
        func_020d44fc(2, func_020debc8(func_020d3688));
        break;
    case 2:
        if (arg->errcode != 0) {
            w->f526 = 0;
            w->cb(0x100, arg);
            break;
        }
        func_020d3120(arg);
        break;
    case 0x15:
        if (func_020d3094())
            w->cb(0x19, NULL);
        break;
    case 0x80:
        switch (arg->f4) {
        case 0x16:
            func_020d86f4();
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
