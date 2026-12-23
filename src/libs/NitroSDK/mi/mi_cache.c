#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_cache.h"
#include "libs/NitroSDK/math/clz.h"
#include "libs/NitroSDK/math/pop.h"
#include "libs/NitroSDK/mi/mi_memory_cpu.h"
#include "libs/NitroSDK/os/os_system.h"

typedef struct UnkStruct_020d5fcc_Node UnkStruct_020d5fcc_Node;

struct UnkStruct_020d5fcc_Node {
    struct UnkStruct_020d5fcc_Node *next;
    u32 idx;
};

#pragma thumb on

void MI_InitCache(UnkStruct_020d5f74 *p, u32 size, u8 *buf, u32 bufSize) {
    u32 n;
    MICachePage *node;
    p->shift = 32 - MATH_CountLeadingZerosFunc(~size & (size - 1));
    p->f10 = 0;
    p->count = 0;
    p->f18 = 0;
    p->f4 = 0;
    p->free = NULL;
    p->fc = 0;
    n = bufSize / (size + sizeof(MICachePage));
    node = (MICachePage *)(buf + n * size);
    p->count += n;
    for (; n != 0; n--) {
        node->pageNo = 0;
        node->buffer = buf;
        node->next = p->free;
        p->free = node;
        buf += size;
        node++;
    }
}

#pragma opt_dead_assignments off

static inline void Append_020d5fcc(UnkStruct_020d5fcc_Node **link, UnkStruct_020d5fcc_Node *n) {
    while (*link != 0)
        link = &(*link)->next;
    *link = n;
}

/* moves the last k pending nodes to the free list */
static inline void Move_020d5fcc(MICache *o, s32 k) {
    UnkStruct_020d5fcc_Node *n;
    UnkStruct_020d5fcc_Node **link;
    s32 i;

    link = (UnkStruct_020d5fcc_Node **)&o->valid;
    n = (UnkStruct_020d5fcc_Node *)o->valid; /* dead: the loop test reads it again */
    i = o->validTotal;

    for (; (n = *link) != 0; link = &n->next) {
        if (--i < k) {
            Append_020d5fcc((UnkStruct_020d5fcc_Node **)&o->invalid, n);
            *link = 0;
            o->validTotal -= k;
            o->invalidTotal += k;
            break;
        }
    }
}

void MIi_TouchCachePages(MICache *o, u32 base, u32 mask) {
    u32 e = OS_DisableInterrupts();
    UnkStruct_020d5fcc_Node **pp = (UnkStruct_020d5fcc_Node **)&o->loading;
    UnkStruct_020d5fcc_Node *n;
    s32 k;

    for (n = (UnkStruct_020d5fcc_Node *)o->loading; n != 0; n = n->next) {
        u32 bit = n->idx - base;
        if (bit < 32 && (mask & (1 << bit)) != 0)
            mask &= ~(1UL << bit);
        pp = &n->next;
    }
    k = MATH_CountPopulation(mask) - o->invalidTotal;
    if (k > 0)
        Move_020d5fcc(o, k);
    while ((n = (UnkStruct_020d5fcc_Node *)o->invalid) != 0 && mask != 0) {
        s32 bit = 32 - MATH_CountLeadingZerosFunc(~mask & (mask - 1));
        o->invalid = (MICachePage *)n->next;
        n->idx = base + bit;
        n->next = 0;
        *pp = n;
        pp = &n->next;
        o->invalidTotal--;
        o->loadingTotal--;
        mask &= ~(1 << bit);
    }
    OS_RestoreInterrupts(e);
    if (mask != 0 && sWarned_mi_cache == 0)
        sWarned_mi_cache = 1;
}

#pragma opt_dead_assignments reset

BOOL MI_ReadCache(MICache *m, u8 *dst, u32 offs, u32 size) {
    BOOL ret = TRUE;
    s32 skip;
    u32 len;
    s32 pos;
    u32 start;
    u32 end;
    u32 e;
    u32 cnt;
    u32 blk;
    MICachePage **pp;
    MICachePage *n;
    u32 mask;

    blk = 1 << m->pageWidth;
    start = offs >> m->pageWidth;
    end = (blk + (offs + size) - 1) >> m->pageWidth;
    while ((cnt = end - start, cnt > 32 ? cnt = 32 : 0, cnt) != 0) {
        mask = (1 << cnt) - 1;
        e = OS_DisableInterrupts();
        for (pp = &m->valid; (n = *pp) != NULL && mask != 0; pp = &(*pp)->next) {
            u32 d = n->pageNo - start;
            if (d < cnt) {
                u32 bit = 1 << d;
                if (mask & bit) {
                    *pp = n->next;
                    n->next = m->valid;
                    pp = &m->valid;
                    m->valid = n;
                    if (dst != NULL) {
                        skip = 0;
                        len = blk;
                        pos = (n->pageNo << m->pageWidth) - offs;
                        if (pos < 0) {
                            len += pos;
                            skip -= pos;
                            pos = 0;
                        }
                        if (pos + len > size) {
                            len = size - pos;
                        }
                        ((void (*)(const void *, void *, u32))MI_CpuCopy)(n->buffer + skip, dst + pos, len);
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

void MI_LoadCache(MICache *p, UnkCb_020d61b4 *cb) {
    MICachePage *node;
    for (;;) {
        s32 e;
        node = p->loading;
        if (node == NULL) {
            break;
        }
        cb->fn(cb->ctx, node->buffer, node->pageNo << p->pageWidth, 1 << p->pageWidth);
        e = OS_DisableInterrupts();
        p->loading = node->next;
        node->next = p->valid;
        p->valid = node;
        p->validTotal++;
        p->loadingTotal++;
        OS_RestoreInterrupts(e);
    }
}

#pragma thumb reset

