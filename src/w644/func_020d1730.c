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

extern UnkWm_020d1730 *data_02129600;
extern u32 data_02129544;

u8 *func_020d48ec(u8 *src, UnkHdr_020d1730 *dst, u32 aid);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020d13c8(u32 aid, u32 state, void *arg);
u16 func_020d1f7c(u16 a, u16 b);

#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_rotateloops off
void func_020d1730(u16 *p, u16 aid) {
    UnkHdr_020d1730 hdr;
    UnkPkt_020d1730 pkt;
    u8 *data;
    u32 state;

    if (aid == 0 || aid > 15) {
        return;
    }
    data = func_020d48ec((u8 *)p + 0xa, &hdr, aid);
    state = data_02129600->state[aid - 1];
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
            func_020d5208(data, &pkt, 0x1d);
            data_02129600->f14a8[aid - 1] = pkt.f0;
            data_02129600->f148a[aid - 1] = pkt.f1a;
            func_020d5208(&pkt.info, &data_02129600->info[aid - 1], 0x16);
            data_02129600->info[aid - 1].aid = aid;
            func_020d13c8(aid, 10, &pkt.info);
        }
        if (state == 10) {
            u8 i;
            u8 cnt = 0;
            u8 idx = data[0x1c];
            if (idx >= 16 || data_02129600->blk[idx].f4e6 == 0 ||
                data_02129600->f14a8[aid - 1] != data_02129600->blk[idx].grp->f14) {
                data_02129600->f1754[aid - 1] = 4;
            } else {
                for (i = 0; i < 16; i++) {
                    if (data_02129600->blk[idx].f4e2 & (1 << i)) {
                        cnt++;
                    }
                }
                if (cnt >= data_02129600->blk[idx].grp->max) {
                    data_02129600->f1754[aid - 1] = 0;
                    func_020d13c8(aid, 11, 0);
                    return;
                }
            }
            switch (data_02129600->f1754[aid - 1]) {
            case 3: {
                u32 bit = 1 << aid;
                if (data_02129600->mask & bit) {
                    break;
                }
                data_02129600->count++;
                data_02129600->mask |= (u16)bit;
                data_02129600->f1526[aid - 1] = idx;
                data_02129600->blk[idx].f4e2 |= (u16)bit;
                data_02129600->blk[idx].f4e4 |= (u16)bit;
                data_02129600->f1754[aid - 1] = 0;
                func_020d13c8(aid, 5, 0);
                return;
            }
            case 4:
                data_02129600->f1754[aid - 1] = 0;
                func_020d13c8(aid, 4, 0);
                return;
            }
        }
        break;
    case 8:
        if (state == 5) {
            func_020d13c8(aid, 14, 0);
            return;
        }
        if (state == 14 && data_02129600->f1754[aid - 1] == 2) {
            u8 idx = data_02129600->f1526[aid - 1];
            data_02129600->blk[idx].f4e0 |= (u16)(1 << aid);
            data_02129600->blk[idx].f4dc = 0;
            data_02129600->f1754[aid - 1] = 0;
            func_020d13c8(aid, 6, 0);
            return;
        }
        break;
    case 9:
        if (state == 6) {
            u8 idx = data_02129600->f1526[aid - 1];
            if (idx != 0xff) {
                data_02129600->blk[idx].f4de = func_020d1f7c(data_02129600->blk[idx].f4de, hdr.f2);
                data_02129544 |= 1 << idx;
                return;
            }
        }
        break;
    case 10:
        if (state == 6) {
            u8 idx = data_02129600->f1526[aid - 1];
            if (idx != 0xff) {
                data_02129600->blk[idx].f4e0 &= (u16)~(1 << aid);
                func_020d13c8(aid, 7, 0);
                return;
            }
        } else if (state == 7 && data_02129600->f1754[aid - 1] == 5) {
            data_02129600->f1754[aid - 1] = 0;
            func_020d13c8(aid, 8, 0);
        }
        break;
    }
}

#pragma thumb reset
