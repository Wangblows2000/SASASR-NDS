#include <nitro/types.h>

typedef struct UnkStruct_020dd554 {
    u8 pad000[0x410];
    u8 blk[4];                          /* 0x410 */
    void *buf;                          /* 0x414 */
    u32 bufSize;                        /* 0x418 */
    u8 pad41c[0x43c - 0x41c];
    u8 dst[0x34];                       /* 0x43c */
    void *allocator;                    /* 0x470 */
    u8 pad474[0x750 - 0x474];
    u8 q[4];                            /* 0x750 */
} UnkStruct_020dd554;

BOOL WFSi_BuildTable(void *blk, void *allocator, u32 a, u32 b, u32 c);
void WBT_RegisterBlock(void *q, void *dst, u32 flags, u32 d, void *buf, u32 size);

#pragma thumb on

BOOL WFSi_RegisterParentTable(UnkStruct_020dd554 *p, u32 a, u32 b, u32 c) {
    BOOL ret = FALSE;
    if (p->buf == NULL && WFSi_BuildTable(p->blk, p->allocator, a, b, c)) {
        WBT_RegisterBlock(p->q, p->dst, 0x20000, 0, p->buf, p->bufSize);
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
