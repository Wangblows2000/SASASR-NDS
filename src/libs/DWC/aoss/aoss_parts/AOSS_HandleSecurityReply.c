// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

typedef struct W60Ctx_02076bd4 W60Ctx_02076bd4;

struct W60Ctx_02076bd4 {
    u8 pad0[0x2c];
    u32 f2c;
    u32 f30;
};

#pragma thumb on

s32 AOSS_HandleSecurityReply(s32 a, W60Pkt_02076bd4 *pkt, s32 *cnt, u8 *d) {
    W60Hdr_02076bd4 *h;
    AossSection *r;

    if (a != 1) {
        (*cnt)++;
        return a;
    }
    h = &pkt->hdr;
    r = &pkt->rec;
    if (AOSS_CheckReplyId((UnkStruct_02076e88 *)(d + 8), (UnkStruct_02076e88 *)h->f10) < 0) {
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
    ((void (*)(void *, s32, u32))AOSS_MemSet)(sAossSecurityInfo, 0, 0x6a0);
    if (AOSS_ParseSecurityInfo(0, (W60Opt_020771f0 *)r, AOSS_NToHs(h->f0a), (W60Obj_020771f0 *)sAossSecurityInfo, ((u8 *)&sAossServerInfo)) < 0) {
        (*cnt)++;
        return a;
    }
    if (!((*(W60Ctx_02076bd4 *)&sAossState).f30 & (*(W60Ctx_02076bd4 *)&sAossState).f2c)) {
        return a;
    }
    *cnt = 0;
    return 2;
}

#pragma thumb reset
