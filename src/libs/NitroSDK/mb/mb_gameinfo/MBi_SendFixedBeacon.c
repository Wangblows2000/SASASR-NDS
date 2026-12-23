#include <nitro/types.h>

#pragma thumb on
#pragma opt_common_subs off

typedef struct UnkInfo_020d2d00 {
    u8 pad0[0x4b2];
    u8 f4b2;         /* 0x4b2 */
    u8 f4b3;         /* 0x4b3 */
    u8 pad4b4;
    u8 f4b5;         /* 0x4b5 */
    u8 pad4b6[2];
    u32 f4b8;        /* 0x4b8 */
} UnkInfo_020d2d00;

typedef struct UnkParent_020d2d00 {
    u8 pad0[0x1c];
    UnkInfo_020d2d00 *info; /* 0x1c */
    u8 *cur;                /* 0x20 */
} UnkParent_020d2d00;

typedef struct UnkState_020d2d00 {
    u8 pad0[4];
    u8 state;   /* 0x4 */
    u8 pad5;
    u8 f6;      /* 0x6 */
    u8 seq;     /* 0x7 */
    u8 count;   /* 0x8 */
    u8 serial;  /* 0x9 */
} UnkState_020d2d00;

typedef struct UnkPkt_020d2d00 {
    u32 f0;      /* 0x0 */
    u8 lo : 2;   /* 0x4 */
    u8 hi : 6;
    u8 f5;       /* 0x5 */
    u8 f6;       /* 0x6 */
    u8 serial;   /* 0x7 */
    u16 sum;     /* 0x8 */
    u8 seq;      /* 0xa */
    u8 count;    /* 0xb */
    u8 len;      /* 0xc */
} UnkPkt_020d2d00;

extern UnkParent_020d2d00 sGameInfoList_mb_gameinfo;
extern UnkPkt_020d2d00 sSendBeacon_mb_gameinfo;
extern u8 data_0212958e[];
extern UnkState_020d2d00 sSendStatus_mb_gameinfo;
extern u8 data_02129588[];

void MIi_CpuClear16(u32 val, void *dst, u32 len);
void MIi_CpuCopy16(const void *src, void *dst, u32 len);
u16 MBi_calc_cksum(const void *data, u32 len);
void WM_SetGameInfo(u32 a, void *data, u32 len, u32 b, u32 c, u8 d);

static inline u32 Or_020d2d00(u32 a, u32 b) { return a | b; }

void MBi_SendFixedBeacon(u32 a0, u16 a1, u8 a2) {
    u8 *end = (u8 *)sGameInfoList_mb_gameinfo.info + 0x358;
    UnkInfo_020d2d00 *info;
    u32 len;
    u32 rest;

    if (sGameInfoList_mb_gameinfo.cur + 0x62 <= end) {
        sSendBeacon_mb_gameinfo.len = 0x62;
    } else {
        sSendBeacon_mb_gameinfo.len = (u8)(end - sGameInfoList_mb_gameinfo.cur);
        len = sSendBeacon_mb_gameinfo.len;
        rest = 0x62;
        rest -= len;
        MIi_CpuClear16(0, data_0212958e + len, rest);
    }
    MIi_CpuCopy16(sGameInfoList_mb_gameinfo.cur, data_0212958e, sSendBeacon_mb_gameinfo.len);
    sSendBeacon_mb_gameinfo.seq = sSendStatus_mb_gameinfo.seq;
    sSendBeacon_mb_gameinfo.count = sSendStatus_mb_gameinfo.count;
    sSendBeacon_mb_gameinfo.lo = sGameInfoList_mb_gameinfo.info->f4b2;
    info = sGameInfoList_mb_gameinfo.info;
    sSendBeacon_mb_gameinfo.f5 = info->f4b3;
    sSendBeacon_mb_gameinfo.f6 = sSendStatus_mb_gameinfo.f6;
    sSendBeacon_mb_gameinfo.f0 = info->f4b8;
    sSendBeacon_mb_gameinfo.hi = info->f4b5;
    sSendBeacon_mb_gameinfo.serial = sSendStatus_mb_gameinfo.serial++;
    sSendBeacon_mb_gameinfo.sum = 0;
    sSendBeacon_mb_gameinfo.sum = MBi_calc_cksum(data_02129588, 0x68);
    sSendStatus_mb_gameinfo.seq++;
    if (sSendStatus_mb_gameinfo.seq < sSendStatus_mb_gameinfo.count) {
        sGameInfoList_mb_gameinfo.cur += 0x62;
    } else {
        sSendStatus_mb_gameinfo.state = 4;
    }
    WM_SetGameInfo(0, &sSendBeacon_mb_gameinfo, 0x70, a0, a1, (u8)Or_020d2d00(1, 2 | a2));
}

#pragma thumb reset
