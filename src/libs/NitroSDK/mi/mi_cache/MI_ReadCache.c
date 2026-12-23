#include <nitro/types.h>

typedef struct UnkNode_020d60c4 {
    struct UnkNode_020d60c4 *next;
    u32 no;
    u8 *data;
} UnkNode_020d60c4;

typedef struct {
    u32 shift;
    UnkNode_020d60c4 *list4;
} UnkStruct_020d60c4;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void MI_CpuCopy(const void *src, void *dst, u32 size);
void MIi_TouchCachePages(UnkStruct_020d60c4 *m, u32 base, u32 mask);

#pragma thumb on
BOOL MI_ReadCache(UnkStruct_020d60c4 *m, u8 *dst, u32 offs, u32 size) {
    BOOL ret = TRUE;
    s32 skip;
    u32 len;
    s32 pos;
    u32 start;
    u32 end;
    u32 e;
    u32 cnt;
    u32 blk;
    UnkNode_020d60c4 **pp;
    UnkNode_020d60c4 *n;
    u32 mask;

    blk = 1 << m->shift;
    start = offs >> m->shift;
    end = (blk + (offs + size) - 1) >> m->shift;
    while ((cnt = end - start, cnt > 32 ? cnt = 32 : 0, cnt) != 0) {
        mask = (1 << cnt) - 1;
        e = OS_DisableInterrupts();
        for (pp = &m->list4; (n = *pp) != NULL && mask != 0; pp = &(*pp)->next) {
            u32 d = n->no - start;
            if (d < cnt) {
                u32 bit = 1 << d;
                if (mask & bit) {
                    *pp = n->next;
                    n->next = m->list4;
                    pp = &m->list4;
                    m->list4 = n;
                    if (dst != NULL) {
                        skip = 0;
                        len = blk;
                        pos = (n->no << m->shift) - offs;
                        if (pos < 0) {
                            len += pos;
                            skip -= pos;
                            pos = 0;
                        }
                        if (pos + len > size) {
                            len = size - pos;
                        }
                        MI_CpuCopy(n->data + skip, dst + pos, len);
                    }
                    mask &= ~bit;
                }
            }
        }
        OS_RestoreInterrupts(e);
        if (mask != 0) {
            ret = FALSE;
            MIi_TouchCachePages(m, start, mask);
        }
        start += cnt;
    }
    return ret;
}
#pragma thumb reset
