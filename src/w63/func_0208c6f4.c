#include <nitro/types.h>
#include "w63/blk.h"

#pragma thumb on

UnkNode_02120390 *func_0208cb98(void *h);
s32 func_020d64c0(s32 v);
void func_020d649c(s32 v);
void func_0208dcf0(UnkNode_02120390 *at, UnkNode_02120390 *n);
void func_020d86f4(void);

#define EX(i) (*(UnkEntry_02120390 *)((u8 *)data_02120390 + (i) * sizeof(UnkEntry_02120390)))

void func_0208c6f4(s32 idx, u32 n, BOOL fromHead) {
    UnkNode_02120390 *node;
    UnkNode_02120390 *p;
    UnkNode_02120390 *q;
    u32 addr;
    s32 irq;

    node = func_0208cb98(EX(idx).f224);
    irq = func_020d64c0(1);
    if (fromHead) {
        for (p = &EX(idx).head; p != &EX(idx).tail; p = q) {
            q = p->next;
            addr = p->addr + p->n * 8;
            if (addr + n * 8 <= q->addr) {
                node->addr = addr;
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
            addr = p->addr - n * 8;
            if (addr >= q->addr + q->n * 8) {
                node->addr = addr;
                func_0208dcf0(p, node);
                break;
            }
        }
        if (p == &EX(idx).head) {
            func_020d86f4();
        }
    }
    func_020d649c(irq);
    node->n = n;
}

#pragma thumb reset
