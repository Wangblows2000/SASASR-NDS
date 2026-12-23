// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_HandlePacket(s32 a, W25Pkt_AOSS_HandlePacket *p, s32 *cnt, void *x) {
    AossPacketHeader *h = &p->h;
    if (AOSS_NToHs(p->h.version) < 1) {
        (*cnt)++;
        return a;
    }
    if (h->protocol != 0x11) {
        (*cnt)++;
        return a;
    }
    if (AOSS_DecodePacket((W60Msg_02076d50 *)&p->h) > 0) {
        (*cnt)++;
        return a;
    }
    switch (AOSS_NToHs(h->type)) {
    case 0x1010:
        a = AOSS_HandleInitReply(a, (W60Pkt_02076af8 *)p, cnt, (u32)x);
        break;
    case 0x2010:
        a = AOSS_HandleSecurityReply(a, (W60Pkt_02076bd4 *)p, cnt, x);
        break;
    case 0x3010:
        a = AOSS_HandleFinishReply(a, (W25Pkt_AOSS_HandleFinishReply *)p, cnt, x);
        break;
    }
    return a;
}

#pragma thumb reset
