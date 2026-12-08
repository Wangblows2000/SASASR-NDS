#include <nitro/types.h>
#include "w42/fndlist.h"

typedef struct {
    u32 head;
    u32 tail;
    void *state;
} UnkFrmHead_020c0790;

typedef struct {
    W42HeapHead head;
    UnkFrmHead_020c0790 frm;
} UnkFrmHeap_020c0790;

void func_020c036c(W42HeapHead *h, u32 sig, u32 start, u32 end, u16 opt);

#pragma thumb on
UnkFrmHeap_020c0790 *func_020c0790(UnkFrmHeap_020c0790 *h, u32 end, u16 opt) {
    UnkFrmHead_020c0790 *f = &h->frm;
    func_020c036c(&h->head, 0x46524d48, (u32)(f + 1), end, opt);
    f->head = h->head.start;
    f->tail = h->head.end;
    f->state = NULL;
    return h;
}
#pragma thumb reset
