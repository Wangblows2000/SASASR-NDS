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

extern UnkParent_020d2d00 data_0212954c;
extern UnkPkt_020d2d00 data_02129580;
extern u8 data_0212958e[];
extern UnkState_020d2d00 data_0212956c;
extern u8 data_02129588[];

void func_020d5040(u32 val, void *dst, u32 len);
void func_020d5058(const void *src, void *dst, u32 len);
u16 func_020d29cc(const void *data, u32 len);
void func_020dfcc0(u32 a, void *data, u32 len, u32 b, u32 c, u8 d);

static inline u32 Or_020d2d00(u32 a, u32 b) { return a | b; }

void func_020d2d00(u32 a0, u16 a1, u8 a2) {
    u8 *end = (u8 *)data_0212954c.info + 0x358;
    UnkInfo_020d2d00 *info;
    u32 len;
    u32 rest;

    if (data_0212954c.cur + 0x62 <= end) {
        data_02129580.len = 0x62;
    } else {
        data_02129580.len = (u8)(end - data_0212954c.cur);
        len = data_02129580.len;
        rest = 0x62;
        rest -= len;
        func_020d5040(0, data_0212958e + len, rest);
    }
    func_020d5058(data_0212954c.cur, data_0212958e, data_02129580.len);
    data_02129580.seq = data_0212956c.seq;
    data_02129580.count = data_0212956c.count;
    data_02129580.lo = data_0212954c.info->f4b2;
    info = data_0212954c.info;
    data_02129580.f5 = info->f4b3;
    data_02129580.f6 = data_0212956c.f6;
    data_02129580.f0 = info->f4b8;
    data_02129580.hi = info->f4b5;
    data_02129580.serial = data_0212956c.serial++;
    data_02129580.sum = 0;
    data_02129580.sum = func_020d29cc(data_02129588, 0x68);
    data_0212956c.seq++;
    if (data_0212956c.seq < data_0212956c.count) {
        data_0212954c.cur += 0x62;
    } else {
        data_0212956c.state = 4;
    }
    func_020dfcc0(0, &data_02129580, 0x70, a0, a1, (u8)Or_020d2d00(1, 2 | a2));
}

#pragma thumb reset
