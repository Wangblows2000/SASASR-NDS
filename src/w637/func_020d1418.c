#include <nitro/types.h>

#pragma thumb on

typedef struct UnkBlk_020d1418 {
    u8 pad0[0x4e0];
    u16 f4e0;   /* 0x4e0 */
    u16 f4e2;   /* 0x4e2 */
    u16 f4e4;   /* 0x4e4 */
    u8 f4e6;    /* 0x4e6 */
    u8 pad4e7[0x5d4 - 0x4e7];
} UnkBlk_020d1418;

typedef struct UnkWm_020d1418 {
    u8 pad0[0x1340];
    u8 f1340[15][0x16];  /* 0x1340 */
    u16 f148a[15];       /* 0x148a */
    u8 f14a8[15][4];     /* 0x14a8 */
    void (*cb)(u32, u32, u32); /* 0x14e4 */
    u32 state[15];       /* 0x14e8 */
    u8 pad1524[2];
    s8 f1526[15];        /* 0x1526 */
    u8 count;            /* 0x1535 */
    u16 mask;            /* 0x1536 */
    u8 pad1538[0x1754 - 0x1538];
    u16 f1754[15];       /* 0x1754 */
    u8 pad1772[0x186c - 0x1772];
    UnkBlk_020d1418 blk[16]; /* 0x186c */
} UnkWm_020d1418;

typedef struct UnkArg_020d1418 {
    u16 apiid;   /* 0x00 */
    u16 err;     /* 0x02 */
    u8 pad4[0xc];
    u16 aid;     /* 0x10 */
} UnkArg_020d1418;

extern UnkWm_020d1418 *data_02129600;

void func_020d13c8(u32 aid, u32 state, void *arg);
void func_020d5174(void *dst, u32 v, u32 n);
void func_020d50b8(u32 v, void *dst, u32 n);
void func_020d4874(u32 aid);
void func_020d1a40(void *arg);
void func_020d1e10(void);
void func_020d2b24(UnkBlk_020d1418 *b, void *p, u32 a, u32 m);
u32 func_020d4484(void);
u32 func_020d4490(void);
u32 func_020d449c(void);
void func_020d2bf8(u32 a, u32 b, u32 c);
void func_020d1f98(u32 a, u32 b);

#define BLK_020d1418(i) ((UnkBlk_020d1418 *)((u8 *)data_02129600 + (i) * 0x5d4 + 0x186c))
#define BLKF_020d1418(i, T, off) (*(T *)((u8 *)data_02129600 + (i) * 0x5d4 + (off)))

void func_020d1418(int cmd, UnkArg_020d1418 *arg) {
    switch (cmd) {
    case 0x15:
        func_020d13c8(0, 1, arg);
        break;
    case 0:
        if (arg->aid != 0 && arg->aid < 16) {
            func_020d13c8(arg->aid, 2, arg);
        }
        break;
    case 1: {
        u16 aid = arg->aid;
        if (aid == 0 || aid >= 16) {
            break;
        }
        data_02129600->f148a[aid - 1] = 0;
        func_020d5174(data_02129600->f14a8[arg->aid - 1], 0, 4);
        func_020d5174(data_02129600->f1340[arg->aid - 1], 0, 0x16);
        func_020d4874(arg->aid);
        data_02129600->f1754[arg->aid - 1] = 0;
        aid = arg->aid;
        if (data_02129600->f1526[aid - 1] != -1) {
            u32 bit = 1 << aid;
            u8 idx = data_02129600->f1526[aid - 1];
            BLKF_020d1418(idx, u16, 0x1d4e) &= (u16)~bit;
            BLKF_020d1418(idx, u16, 0x1d50) |= (u16)bit;
            data_02129600->f1526[aid - 1] = -1;
            BLKF_020d1418(idx, u16, 0x1d4c) &= (u16)~bit;
        }
        if (data_02129600->mask & (1 << arg->aid)) {
            data_02129600->count--;
            data_02129600->mask &= (u16)~(1 << arg->aid);
        }
        if (data_02129600->state[arg->aid - 1] == 8) {
            func_020d13c8(arg->aid, 9, 0);
        }
        func_020d13c8(arg->aid, 3, arg);
        data_02129600->state[arg->aid - 1] = 0;
        break;
    }
    case 3:
        func_020d1a40(arg);
        break;
    case 0x11:
        break;
    case 0x19:
        func_020d1e10();
        break;
    case 0x1c: {
        u8 i;
        for (i = 0; i < 16; i++) {
            UnkWm_020d1418 *w = data_02129600;
            if (*((u8 *)w + i * 0x5d4 + 0x1d52) != 0 && *(u16 *)((u8 *)w + i * 0x5d4 + 0x1d50) != 0) {
                func_020d2b24(&w->blk[i], w->f1340, *(u16 *)((u8 *)w + i * 0x5d4 + 0x1d4e), *(u16 *)((u8 *)w + i * 0x5d4 + 0x1d50));
                BLKF_020d1418(i, u16, 0x1d50) = 0;
            }
        }
        func_020d2bf8(func_020d4484(), func_020d4490(), func_020d449c());
        break;
    }
    case 0xff:
        switch (arg->err) {
        case 1:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
            func_020d1f98(0, 9);
            break;
        case 0:
        case 2:
        case 3:
        case 7:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        default:
            func_020d1f98(0, 8);
            break;
        }
        break;
    case 0x100:
        switch (arg->apiid) {
        case 0:
        case 7:
        case 8:
        case 13:
        case 14:
        case 15:
        case 17:
        case 18:
        case 21:
        case 25:
        case 29:
            func_020d1f98(0, 9);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 9:
        case 10:
        case 11:
        case 12:
        case 16:
        case 19:
        case 20:
        case 22:
        case 23:
        case 24:
        case 26:
        case 27:
        case 28:
        default:
            func_020d1f98(0, 8);
            break;
        }
        break;
    }
    if (cmd == 0x11) {
        void (*cb)(u32, u32, u32) = data_02129600->cb;
        func_020d50b8(0, data_02129600, 0x7d00);
        data_02129600 = 0;
        if (cb != 0) {
            cb(0, 0xc, 0);
        }
    }
}

#pragma thumb reset
