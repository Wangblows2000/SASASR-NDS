#include <nitro/types.h>

typedef struct UnkStruct_020d5fcc_Node {
    struct UnkStruct_020d5fcc_Node *next;
    u32 idx;
} UnkStruct_020d5fcc_Node;

typedef struct {
    u32 pad;
    UnkStruct_020d5fcc_Node *pend;
    UnkStruct_020d5fcc_Node *free;
    UnkStruct_020d5fcc_Node *active;
    s32 npend;
    s32 nfree;
    s32 nwant;
} UnkStruct_020d5fcc;

extern u32 sWarned_mi_cache;
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
s32 MATH_CountPopulation(u32 mask);
s32 MATH_CountLeadingZerosFunc(u32 x);

#pragma thumb on
#pragma opt_dead_assignments off

static inline void Append_020d5fcc(UnkStruct_020d5fcc_Node **link, UnkStruct_020d5fcc_Node *n) {
    while (*link != 0)
        link = &(*link)->next;
    *link = n;
}

/* moves the last k pending nodes to the free list */
static inline void Move_020d5fcc(UnkStruct_020d5fcc *o, s32 k) {
    UnkStruct_020d5fcc_Node *n;
    UnkStruct_020d5fcc_Node **link;
    s32 i;

    link = &o->pend;
    n = o->pend; /* dead: the loop test reads it again */
    i = o->npend;

    for (; (n = *link) != 0; link = &n->next) {
        if (--i < k) {
            Append_020d5fcc(&o->free, n);
            *link = 0;
            o->npend -= k;
            o->nfree += k;
            break;
        }
    }
}

void MIi_TouchCachePages(UnkStruct_020d5fcc *o, u32 base, u32 mask) {
    u32 e = OS_DisableInterrupts();
    UnkStruct_020d5fcc_Node **pp = &o->active;
    UnkStruct_020d5fcc_Node *n;
    s32 k;

    for (n = o->active; n != 0; n = n->next) {
        u32 bit = n->idx - base;
        if (bit < 32 && (mask & (1 << bit)) != 0)
            mask &= ~(1UL << bit);
        pp = &n->next;
    }
    k = MATH_CountPopulation(mask) - o->nfree;
    if (k > 0)
        Move_020d5fcc(o, k);
    while ((n = o->free) != 0 && mask != 0) {
        s32 bit = 32 - MATH_CountLeadingZerosFunc(~mask & (mask - 1));
        o->free = n->next;
        n->idx = base + bit;
        n->next = 0;
        *pp = n;
        pp = &n->next;
        o->nfree--;
        o->nwant--;
        mask &= ~(1 << bit);
    }
    OS_RestoreInterrupts(e);
    if (mask != 0 && sWarned_mi_cache == 0)
        sWarned_mi_cache = 1;
}

#pragma opt_dead_assignments reset
#pragma thumb reset
