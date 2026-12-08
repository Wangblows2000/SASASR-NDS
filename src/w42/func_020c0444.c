#include <nitro/types.h>
#include "w42/fndlist.h"

typedef struct {
    u32 start;
    u32 end;
} UnkRegion_020c0444;

typedef struct {
    void *head;
    void *tail;
} UnkBlkList_020c0444;

typedef struct {
    UnkBlkList_020c0444 freeList;
    UnkBlkList_020c0444 usedList;
    u16 group;
    union {
        u16 word;
        struct {
            u16 mode : 1;
            u16 rest : 15;
        } bits;
    } attr;
} UnkExpHead_020c0444;

typedef struct {
    W42HeapHead head;
    UnkExpHead_020c0444 exp;
} UnkExpHeap_020c0444;

void func_020c036c(W42HeapHead *h, u32 sig, u32 start, u32 end, u16 opt);
void *func_020c0428(UnkRegion_020c0444 *r, u16 sig);

#pragma thumb on
UnkExpHeap_020c0444 *func_020c0444(UnkExpHeap_020c0444 *h, u32 end, u16 opt) {
    UnkExpHead_020c0444 *e = &h->exp;
    UnkRegion_020c0444 r;
    void *blk;
    func_020c036c(&h->head, 0x45585048, (u32)(e + 1), end, opt);
    e->attr.word = 0;
    e->group = 0;
    e->attr.bits.mode = 0;
    r.start = h->head.start;
    r.end = h->head.end;
    blk = func_020c0428(&r, 0x4652);
    e->freeList.head = blk;
    e->freeList.tail = blk;
    e->usedList.head = NULL;
    e->usedList.tail = NULL;
    return h;
}
#pragma thumb reset
