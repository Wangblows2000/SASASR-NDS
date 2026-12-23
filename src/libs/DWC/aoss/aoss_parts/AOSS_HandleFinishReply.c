// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_HandleFinishReply(s32 a, W25Pkt_AOSS_HandleFinishReply *p, s32 *cnt, UnkStruct_02076cac *x) {
    AossSection *b;
    if (a != 2) {
        (*cnt)++;
        return a;
    }
    b = &p->h.body;
    if (AOSS_CheckReplyId((UnkStruct_02076e88 *)x->f10, (UnkStruct_02076e88 *)((W25PktHdr *)((u8 *)p + 0xc))->f10) < 0) {
        (*cnt)++;
        return a;
    }
    if (b->type != 7) {
        (*cnt)++;
        return a;
    }
    if (AOSS_NToHs(b->length) == 0) {
        (*cnt)++;
        return a;
    }
    if (AOSS_NToHl(b->u.value) == 0) {
        return 100;
    }
    if (AOSS_NToHl(b->u.value) == -2) {
        AOSS_SetError(0x14);
        return -1;
    }
    if (AOSS_NToHl(b->u.value) == -3) {
        AOSS_SetError(0x15);
        return -1;
    }
    AOSS_SetError(0x18);
    return -1;
}

#pragma thumb reset
