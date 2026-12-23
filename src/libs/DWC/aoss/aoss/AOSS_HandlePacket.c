// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/pkt.h>

#pragma thumb on

s32 AOSS_DecodePacket(W25PktHdr *h);
s32 AOSS_HandleInitReply(s32 a, W25Pkt *p, s32 *cnt, void *x);
s32 AOSS_HandleSecurityReply(s32 a, W25Pkt *p, s32 *cnt, void *x);
s32 AOSS_HandleFinishReply(s32 a, W25Pkt *p, s32 *cnt, void *x);

s32 AOSS_HandlePacket(s32 a, W25Pkt *p, s32 *cnt, void *x) {
    W25PktHdr *h = &p->h;
    if (AOSS_NToHs(p->h.f0) < 1) {
        (*cnt)++;
        return a;
    }
    if (h->fF != 0x11) {
        (*cnt)++;
        return a;
    }
    if (AOSS_DecodePacket(&p->h) > 0) {
        (*cnt)++;
        return a;
    }
    switch (AOSS_NToHs(h->f6)) {
    case 0x1010:
        a = AOSS_HandleInitReply(a, p, cnt, x);
        break;
    case 0x2010:
        a = AOSS_HandleSecurityReply(a, p, cnt, x);
        break;
    case 0x3010:
        a = AOSS_HandleFinishReply(a, p, cnt, x);
        break;
    }
    return a;
}

#pragma thumb reset
