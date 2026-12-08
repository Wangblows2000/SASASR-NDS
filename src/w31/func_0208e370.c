#include <nitro/types.h>
#include <w31/lay.h>

#pragma thumb on

UnkNode_0208e2fc *func_0208cb98(u32);
s32 func_020d64c0(s32);
void func_020d649c(s32);
void func_0208dcf0(UnkNode_0208e2fc *, UnkNode_0208e2fc *);
extern UnkStruct_02120404 *data_02120404;

UnkNode_0208e2fc *func_0208e370(s32 idx, void *fn, u32 arg, u8 prio, u8 flag) {
    UnkNode_0208e2fc *p;
    s32 s;
    UnkNode_0208e2fc *n;
    p = func_0208cb98(data_02120404[idx].unk0);
    p->fn = fn;
    p->arg = arg;
    p->prio = prio;
    p->unk11 = flag;
    s = func_020d64c0(1);
    n = data_02120404[idx].head;
    for (;;) {
        if (prio < n->prio) {
            func_0208dcf0(n, p);
            break;
        }
        n = n->next;
    }
    func_020d649c(s);
    return p;
}

#pragma thumb reset
