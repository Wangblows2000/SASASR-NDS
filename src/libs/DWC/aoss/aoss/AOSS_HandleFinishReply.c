// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/pkt.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    u8 f10[8];
} UnkStruct_02076cac;

s32 AOSS_CheckReplyId(void *a, void *b);
void AOSS_SetError(s32 code);

s32 AOSS_HandleFinishReply(s32 a, W25Pkt *p, s32 *cnt, UnkStruct_02076cac *x) {
    W25PktBody *b;
    if (a != 2) {
        (*cnt)++;
        return a;
    }
    b = &p->h.body;
    if (AOSS_CheckReplyId(x->f10, ((W25PktHdr *)((u8 *)p + 0xc))->f10) < 0) {
        (*cnt)++;
        return a;
    }
    if (b->type != 7) {
        (*cnt)++;
        return a;
    }
    if (AOSS_NToHs(b->f2) == 0) {
        (*cnt)++;
        return a;
    }
    if (AOSS_NToHl(b->f4) == 0) {
        return 100;
    }
    if (AOSS_NToHl(b->f4) == -2) {
        AOSS_SetError(0x14);
        return -1;
    }
    if (AOSS_NToHl(b->f4) == -3) {
        AOSS_SetError(0x15);
        return -1;
    }
    AOSS_SetError(0x18);
    return -1;
}

#pragma thumb reset
