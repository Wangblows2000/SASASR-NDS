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

extern UnkWm_020d1418 *gMBParentWork;

void MBi_CommChangeParentState(u32 aid, u32 state, void *arg);
void MI_CpuFill8(void *dst, u32 v, u32 n);
void MIi_CpuClearFast(u32 v, void *dst, u32 n);
void MBi_ClearParentPieceBuffer(u32 aid);
void MBi_CommParentRecvData(void *arg);
void MBi_CommParentSendData(void);
void MB_UpdateGameInfoMember(UnkBlk_020d1418 *b, void *p, u32 a, u32 m);
u32 MBi_GetGgid(void);
u32 MBi_GetTgid(void);
u32 MBi_GetAttribute(void);
void MB_SendGameInfoBeacon(u32 a, u32 b, u32 c);
void MBi_CommCallParentError(u32 a, u32 b);

#define BLK_020d1418(i) ((UnkBlk_020d1418 *)((u8 *)gMBParentWork + (i) * 0x5d4 + 0x186c))
#define BLKF_020d1418(i, T, off) (*(T *)((u8 *)gMBParentWork + (i) * 0x5d4 + (off)))

void MBi_CommParentCallback(int cmd, UnkArg_020d1418 *arg) {
    switch (cmd) {
    case 0x15:
        MBi_CommChangeParentState(0, 1, arg);
        break;
    case 0:
        if (arg->aid != 0 && arg->aid < 16) {
            MBi_CommChangeParentState(arg->aid, 2, arg);
        }
        break;
    case 1: {
        u16 aid = arg->aid;
        if (aid == 0 || aid >= 16) {
            break;
        }
        gMBParentWork->f148a[aid - 1] = 0;
        MI_CpuFill8(gMBParentWork->f14a8[arg->aid - 1], 0, 4);
        MI_CpuFill8(gMBParentWork->f1340[arg->aid - 1], 0, 0x16);
        MBi_ClearParentPieceBuffer(arg->aid);
        gMBParentWork->f1754[arg->aid - 1] = 0;
        aid = arg->aid;
        if (gMBParentWork->f1526[aid - 1] != -1) {
            u32 bit = 1 << aid;
            u8 idx = gMBParentWork->f1526[aid - 1];
            BLKF_020d1418(idx, u16, 0x1d4e) &= (u16)~bit;
            BLKF_020d1418(idx, u16, 0x1d50) |= (u16)bit;
            gMBParentWork->f1526[aid - 1] = -1;
            BLKF_020d1418(idx, u16, 0x1d4c) &= (u16)~bit;
        }
        if (gMBParentWork->mask & (1 << arg->aid)) {
            gMBParentWork->count--;
            gMBParentWork->mask &= (u16)~(1 << arg->aid);
        }
        if (gMBParentWork->state[arg->aid - 1] == 8) {
            MBi_CommChangeParentState(arg->aid, 9, 0);
        }
        MBi_CommChangeParentState(arg->aid, 3, arg);
        gMBParentWork->state[arg->aid - 1] = 0;
        break;
    }
    case 3:
        MBi_CommParentRecvData(arg);
        break;
    case 0x11:
        break;
    case 0x19:
        MBi_CommParentSendData();
        break;
    case 0x1c: {
        u8 i;
        for (i = 0; i < 16; i++) {
            UnkWm_020d1418 *w = gMBParentWork;
            if (*((u8 *)w + i * 0x5d4 + 0x1d52) != 0 && *(u16 *)((u8 *)w + i * 0x5d4 + 0x1d50) != 0) {
                MB_UpdateGameInfoMember(&w->blk[i], w->f1340, *(u16 *)((u8 *)w + i * 0x5d4 + 0x1d4e), *(u16 *)((u8 *)w + i * 0x5d4 + 0x1d50));
                BLKF_020d1418(i, u16, 0x1d50) = 0;
            }
        }
        MB_SendGameInfoBeacon(MBi_GetGgid(), MBi_GetTgid(), MBi_GetAttribute());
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
            MBi_CommCallParentError(0, 9);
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
            MBi_CommCallParentError(0, 8);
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
            MBi_CommCallParentError(0, 9);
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
            MBi_CommCallParentError(0, 8);
            break;
        }
        break;
    }
    if (cmd == 0x11) {
        void (*cb)(u32, u32, u32) = gMBParentWork->cb;
        MIi_CpuClearFast(0, gMBParentWork, 0x7d00);
        gMBParentWork = 0;
        if (cb != 0) {
            cb(0, 0xc, 0);
        }
    }
}

#pragma thumb reset
