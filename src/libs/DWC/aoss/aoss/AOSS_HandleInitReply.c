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

extern u8 sAossServerInfo[];
extern u32 sAossState;
s32 AOSS_CheckReplyId(u32 d, u8 *p);
u32 AOSS_NToHs(u16 v);
s32 AOSS_NToHl(u32 v);
void AOSS_SetError(s32 err);
s32 AOSS_ParseServerInfo(u32 *p, u8 *q);
u32 AOSS_IsEncryptionSupported(u32 v);

s32 AOSS_HandleInitReply(s32 a, W60Pkt_02076af8 *pkt, s32 *cnt, u32 d) {
    W60Hdr_02076af8 *h;
    W60Rec_02076af8 *r;
    s32 res;

    if (a != 0) {
        (*cnt)++;
        return a;
    }
    h = &pkt->hdr;
    r = &pkt->rec;
    if (AOSS_CheckReplyId(d, h->f10) < 0) {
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
    if (r->type != 1) {
        (*cnt)++;
        return a;
    }
    res = AOSS_ParseServerInfo(&r->f4, sAossServerInfo);
    if (res < 0) {
        if (res == -2) {
            AOSS_SetError(0x16);
            return -1;
        }
        (*cnt)++;
        return a;
    }
    sAossState = AOSS_IsEncryptionSupported(AOSS_NToHs(h->f0c));
    *cnt = 0;
    return 1;
}

#pragma thumb reset
