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

extern u8 sAossSecurityInfo[];
extern u8 sAossServerInfo[];
extern W60Ctx_02076bd4 sAossState;
s32 AOSS_CheckReplyId(u8 *d, u8 *p);
u32 AOSS_NToHs(u16 v);
s32 AOSS_NToHl(u32 v);
void AOSS_SetError(s32 err);
void AOSS_MemSet(void *dst, s32 v, u32 n);
s32 AOSS_ParseSecurityInfo(s32 a, W60Rec_02076bd4 *r, u32 n, u8 *buf, u8 *q);

s32 AOSS_HandleSecurityReply(s32 a, W60Pkt_02076bd4 *pkt, s32 *cnt, u8 *d) {
    W60Hdr_02076bd4 *h;
    W60Rec_02076bd4 *r;

    if (a != 1) {
        (*cnt)++;
        return a;
    }
    h = &pkt->hdr;
    r = &pkt->rec;
    if (AOSS_CheckReplyId(d + 8, h->f10) < 0) {
        (*cnt)++;
        return a;
    }
    if (AOSS_NToHs(r->f2) == 0) {
        (*cnt)++;
        return a;
    }
    if (r->type == 7) {
        if (AOSS_NToHl(r->f4) == -2) {
            AOSS_SetError(0x14);
        } else if (AOSS_NToHl(r->f4) == -3) {
            AOSS_SetError(0x15);
        } else {
            AOSS_SetError(0x18);
        }
        return -1;
    }
    AOSS_MemSet(sAossSecurityInfo, 0, 0x6a0);
    if (AOSS_ParseSecurityInfo(0, r, AOSS_NToHs(h->f0a), sAossSecurityInfo, sAossServerInfo) < 0) {
        (*cnt)++;
        return a;
    }
    if (!(sAossState.f30 & sAossState.f2c)) {
        return a;
    }
    *cnt = 0;
    return 2;
}

#pragma thumb reset
