// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 type;    /* 0x00 */
    u8 pad1;
    u16 f2;     /* 0x02 */
    u32 f4;     /* 0x04 */
} W60Rec_02076bd4;

typedef struct {
    u8 pad0[0xa];
    u16 f0a;    /* 0x0a */
    u16 f0c;    /* 0x0c */
    u8 pad0e[2];
    u8 f10[4];  /* 0x10 */
} W60Hdr_02076bd4;

typedef struct {
    u8 pad0[0xc];
    W60Hdr_02076bd4 hdr;  /* 0x0c */
    u8 pad20[4];
    W60Rec_02076bd4 rec;  /* 0x24 */
} W60Pkt_02076bd4;

typedef struct {
    u8 pad0[0x2c];
    u32 f2c;
    u32 f30;
} W60Ctx_02076bd4;

extern u8 data_0211e434[];
extern u8 data_0211ddb4[];
extern W60Ctx_02076bd4 data_0211dd74;
s32 func_02076e88(u8 *d, u8 *p);
u32 func_02077ce0(u16 v);
s32 func_02077cb8(u32 v);
void func_02076708(s32 err);
void func_02077bd4(void *dst, s32 v, u32 n);
s32 func_020771f0(s32 a, W60Rec_02076bd4 *r, u32 n, u8 *buf, u8 *q);

s32 func_02076bd4(s32 a, W60Pkt_02076bd4 *pkt, s32 *cnt, u8 *d) {
    W60Hdr_02076bd4 *h;
    W60Rec_02076bd4 *r;

    if (a != 1) {
        (*cnt)++;
        return a;
    }
    h = &pkt->hdr;
    r = &pkt->rec;
    if (func_02076e88(d + 8, h->f10) < 0) {
        (*cnt)++;
        return a;
    }
    if (func_02077ce0(r->f2) == 0) {
        (*cnt)++;
        return a;
    }
    if (r->type == 7) {
        if (func_02077cb8(r->f4) == -2) {
            func_02076708(0x14);
        } else if (func_02077cb8(r->f4) == -3) {
            func_02076708(0x15);
        } else {
            func_02076708(0x18);
        }
        return -1;
    }
    func_02077bd4(data_0211e434, 0, 0x6a0);
    if (func_020771f0(0, r, func_02077ce0(h->f0a), data_0211e434, data_0211ddb4) < 0) {
        (*cnt)++;
        return a;
    }
    if (!(data_0211dd74.f30 & data_0211dd74.f2c)) {
        return a;
    }
    *cnt = 0;
    return 2;
}

#pragma thumb reset
