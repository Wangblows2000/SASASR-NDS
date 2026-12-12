#include <nitro/types.h>
#include "w63/blk2.h"

#pragma thumb on

UnkNode_021203cc *func_0208cb98(void *h);
s32 func_020d64c0(s32 v);
void func_020d649c(s32 v);
void func_0208dcf0(UnkNode_021203cc *at, UnkNode_021203cc *n);
void func_020d86f4(void);

#define EX(i) (*(UnkEntry_021203cc *)((u8 *)data_021203cc + (i) * sizeof(UnkEntry_021203cc)))

UnkNode_021203cc *func_0208df1c(s32 idx, s32 size, u8 fromHead, u32 *out) {
    UnkNode_021203cc *node;
    UnkNode_021203cc *p;
    UnkNode_021203cc *q;
    s32 pos;
    s32 n;
    s32 irq;

    node = func_0208cb98(EX(idx).f19c);
    n = (s32)((size + 3) & ~3) >> 2;
    node->len = n;
    irq = func_020d64c0(1);
    if (fromHead) {
        for (p = &EX(idx).head; p != &EX(idx).tail; p = q) {
            q = p->next;
            pos = p->pos + p->len;
            if (pos + n <= q->pos) {
                node->pos = pos;
                func_0208dcf0(q, node);
                break;
            }
        }
        if (p == &EX(idx).tail) {
            func_020d86f4();
        }
    } else {
        for (p = &EX(idx).tail; p != &EX(idx).head; p = q) {
            q = p->prev;
            pos = p->pos - n;
            if (pos >= q->pos + q->len) {
                node->pos = pos;
                func_0208dcf0(p, node);
                break;
            }
        }
        if (p == &EX(idx).head) {
            func_020d86f4();
        }
    }
    *out = node->pos;
    func_020d649c(irq);
    return node;
}

#pragma thumb reset
