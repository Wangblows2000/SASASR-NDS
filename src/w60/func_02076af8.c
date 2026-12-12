// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 type;    /* 0x00 */
    u8 pad1;
    u16 f2;     /* 0x02 */
    u32 f4;     /* 0x04 */
} W60Rec_02076af8;

typedef struct {
    u8 pad0[0xc];
    u16 f0c;    /* 0x0c */
    u8 pad0e[2];
    u8 f10[4];  /* 0x10 */
} W60Hdr_02076af8;

typedef struct {
    u8 pad0[0xc];
    W60Hdr_02076af8 hdr;  /* 0x0c */
    u8 pad20[4];
    W60Rec_02076af8 rec;  /* 0x24 */
} W60Pkt_02076af8;

extern u8 data_0211ddb4[];
extern u32 data_0211dd74;
s32 func_02076e88(u32 d, u8 *p);
u32 func_02077ce0(u16 v);
s32 func_02077cb8(u32 v);
void func_02076708(s32 err);
s32 func_02076ed4(u32 *p, u8 *q);
u32 func_02077300(u32 v);

s32 func_02076af8(s32 a, W60Pkt_02076af8 *pkt, s32 *cnt, u32 d) {
    W60Hdr_02076af8 *h;
    W60Rec_02076af8 *r;
    s32 res;

    if (a != 0) {
        (*cnt)++;
        return a;
    }
    h = &pkt->hdr;
    r = &pkt->rec;
    if (func_02076e88(d, h->f10) < 0) {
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
    if (r->type != 1) {
        (*cnt)++;
        return a;
    }
    res = func_02076ed4(&r->f4, data_0211ddb4);
    if (res < 0) {
        if (res == -2) {
            func_02076708(0x16);
            return -1;
        }
        (*cnt)++;
        return a;
    }
    data_0211dd74 = func_02077300(func_02077ce0(h->f0c));
    *cnt = 0;
    return 1;
}

#pragma thumb reset
