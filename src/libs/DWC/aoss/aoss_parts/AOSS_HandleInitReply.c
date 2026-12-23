// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_HandleInitReply(s32 a, W60Pkt_02076af8 *pkt, s32 *cnt, u32 d) {
    W60Hdr_02076af8 *h;
    AossSection *r;
    s32 res;

    if (a != 0) {
        (*cnt)++;
        return a;
    }
    h = &pkt->hdr;
    r = &pkt->rec;
    if (AOSS_CheckReplyId((UnkStruct_02076e88 *)d, (UnkStruct_02076e88 *)h->f10) < 0) {
        (*cnt)++;
        return a;
    }
    if (AOSS_NToHs(r->length) == 0) {
        (*cnt)++;
        return a;
    }
    if (r->type == 7) {
        if (AOSS_NToHl(r->u.value) == -2) {
            AOSS_SetError(0x14);
        } else if (AOSS_NToHl(r->u.value) == -3) {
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
    res = AOSS_ParseServerInfo((u8 *)&r->u.value, (UnkStruct_02076ed4 *)((u8 *)&sAossServerInfo));
    if (res < 0) {
        if (res == -2) {
            AOSS_SetError(0x16);
            return -1;
        }
        (*cnt)++;
        return a;
    }
    sAossState = (AossState *)AOSS_IsEncryptionSupported(AOSS_NToHs(h->f0c));
    *cnt = 0;
    return 1;
}

#pragma thumb reset
