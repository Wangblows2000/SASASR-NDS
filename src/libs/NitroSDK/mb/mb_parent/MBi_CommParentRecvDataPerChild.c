#include <nitro/types.h>

#pragma thumb on

typedef struct UnkGrp_020d1730 {
    u8 pad0[0x14];
    u32 f14;    /* 0x14 */
    u8 max;     /* 0x18 */
} UnkGrp_020d1730;

typedef struct UnkBlk_020d1730 {
    u8 pad0[0x4d4];
    UnkGrp_020d1730 *grp; /* 0x4d4 */
    u8 pad4d8[4];
    u16 f4dc;   /* 0x4dc */
    u16 f4de;   /* 0x4de */
    u16 f4e0;   /* 0x4e0 */
    u16 f4e2;   /* 0x4e2 */
    u16 f4e4;   /* 0x4e4 */
    u8 f4e6;    /* 0x4e6 */
    u8 pad4e7[0x5d4 - 0x4e7];
} UnkBlk_020d1730;

typedef struct UnkInfo_020d1730 {
    u8 lo : 4;
    u8 aid : 4;
    u8 rest[0x15];
} UnkInfo_020d1730;

typedef struct UnkWm_020d1730 {
    u8 pad0[0x1340];
    UnkInfo_020d1730 info[15]; /* 0x1340 */
    u16 f148a[15];       /* 0x148a */
    u32 f14a8[15];       /* 0x14a8 */
    void *cb;            /* 0x14e4 */
    u32 state[15];       /* 0x14e8 */
    u8 pad1524[2];
    u8 f1526[15];        /* 0x1526 */
    u8 count;            /* 0x1535 */
    u16 mask;            /* 0x1536 */
    u8 pad1538[0x1754 - 0x1538];
    u16 f1754[15];       /* 0x1754 */
    u8 pad1772[0x186c - 0x1772];
    UnkBlk_020d1730 blk[16]; /* 0x186c */
} UnkWm_020d1730;

typedef struct UnkPkt_020d1730 {
    u32 f0;
    UnkInfo_020d1730 info; /* 0x04 */
    u16 f1a;               /* 0x1a */
    u8 f1c;
} UnkPkt_020d1730;

typedef struct UnkHdr_020d1730 {
    u8 type;   /* 0x00 */
    u8 pad1;
    u16 f2;    /* 0x02 */
    u8 pad4[0x10];
} UnkHdr_020d1730;

extern UnkWm_020d1730 *gMBParentWork;
extern u32 sNextBlockFlags_mb_parent;

u8 *MBi_SetRecvBufferFromChild(u8 *src, UnkHdr_020d1730 *dst, u32 aid);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void MBi_CommChangeParentState(u32 aid, u32 state, void *arg);
u16 MBi_calc_nextblock(u16 a, u16 b);

#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_rotateloops off
void MBi_CommParentRecvDataPerChild(u16 *p, u16 aid) {
    UnkHdr_020d1730 hdr;
    UnkPkt_020d1730 pkt;
    u8 *data;
    u32 state;

    if (aid == 0 || aid > 15) {
        return;
    }
    data = MBi_SetRecvBufferFromChild((u8 *)p + 0xa, &hdr, aid);
    state = gMBParentWork->state[aid - 1];
    switch (hdr.type) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 11:
        break;
    case 7:
        if (data == 0) {
            break;
        }
        if (state == 2) {
            MI_CpuCopy8(data, &pkt, 0x1d);
            gMBParentWork->f14a8[aid - 1] = pkt.f0;
            gMBParentWork->f148a[aid - 1] = pkt.f1a;
            MI_CpuCopy8(&pkt.info, &gMBParentWork->info[aid - 1], 0x16);
            gMBParentWork->info[aid - 1].aid = aid;
            MBi_CommChangeParentState(aid, 10, &pkt.info);
        }
        if (state == 10) {
            u8 i;
            u8 cnt = 0;
            u8 idx = data[0x1c];
            if (idx >= 16 || gMBParentWork->blk[idx].f4e6 == 0 ||
                gMBParentWork->f14a8[aid - 1] != gMBParentWork->blk[idx].grp->f14) {
                gMBParentWork->f1754[aid - 1] = 4;
            } else {
                for (i = 0; i < 16; i++) {
                    if (gMBParentWork->blk[idx].f4e2 & (1 << i)) {
                        cnt++;
                    }
                }
                if (cnt >= gMBParentWork->blk[idx].grp->max) {
                    gMBParentWork->f1754[aid - 1] = 0;
                    MBi_CommChangeParentState(aid, 11, 0);
                    return;
                }
            }
            switch (gMBParentWork->f1754[aid - 1]) {
            case 3: {
                u32 bit = 1 << aid;
                if (gMBParentWork->mask & bit) {
                    break;
                }
                gMBParentWork->count++;
                gMBParentWork->mask |= (u16)bit;
                gMBParentWork->f1526[aid - 1] = idx;
                gMBParentWork->blk[idx].f4e2 |= (u16)bit;
                gMBParentWork->blk[idx].f4e4 |= (u16)bit;
                gMBParentWork->f1754[aid - 1] = 0;
                MBi_CommChangeParentState(aid, 5, 0);
                return;
            }
            case 4:
                gMBParentWork->f1754[aid - 1] = 0;
                MBi_CommChangeParentState(aid, 4, 0);
                return;
            }
        }
        break;
    case 8:
        if (state == 5) {
            MBi_CommChangeParentState(aid, 14, 0);
            return;
        }
        if (state == 14 && gMBParentWork->f1754[aid - 1] == 2) {
            u8 idx = gMBParentWork->f1526[aid - 1];
            gMBParentWork->blk[idx].f4e0 |= (u16)(1 << aid);
            gMBParentWork->blk[idx].f4dc = 0;
            gMBParentWork->f1754[aid - 1] = 0;
            MBi_CommChangeParentState(aid, 6, 0);
            return;
        }
        break;
    case 9:
        if (state == 6) {
            u8 idx = gMBParentWork->f1526[aid - 1];
            if (idx != 0xff) {
                gMBParentWork->blk[idx].f4de = MBi_calc_nextblock(gMBParentWork->blk[idx].f4de, hdr.f2);
                sNextBlockFlags_mb_parent |= 1 << idx;
                return;
            }
        }
        break;
    case 10:
        if (state == 6) {
            u8 idx = gMBParentWork->f1526[aid - 1];
            if (idx != 0xff) {
                gMBParentWork->blk[idx].f4e0 &= (u16)~(1 << aid);
                MBi_CommChangeParentState(aid, 7, 0);
                return;
            }
        } else if (state == 7 && gMBParentWork->f1754[aid - 1] == 5) {
            gMBParentWork->f1754[aid - 1] = 0;
            MBi_CommChangeParentState(aid, 8, 0);
        }
        break;
    }
}

#pragma thumb reset
