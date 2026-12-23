#include <nitro/types.h>

#pragma thumb on
#pragma opt_propagation off

typedef struct {
    u8 pad[0xf8];
    s32 size;
    u8 padfc[4];
    u16 rd;
    u16 wr;
} UnkStruct_020b7dd0_q;

typedef struct {
    u8 pad[0xa4];
    UnkStruct_020b7dd0_q *q;
} UnkStruct_020b7dd0;

s32 SOCLi_GetWriteBufferFreeSize(UnkStruct_020b7dd0 *p) {
    UnkStruct_020b7dd0_q *q = p->q;
    s32 size = q->size;
    s32 rd = q->rd;
    s32 n = q->wr - rd - 1;
    if (n < 0) {
        n += size;
    }
    return n;
}

#pragma thumb reset
