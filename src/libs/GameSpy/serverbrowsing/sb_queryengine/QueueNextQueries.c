#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[8];
    s32 f10;
    u8 f14[8];
    s32 f1c;
} UnkMgr_020b273c;

void *FIFOGetFirst(void *list);
void QEStartQuery(UnkMgr_020b273c *m, void *p);

void QueueNextQueries(UnkMgr_020b273c *m) {
    while (m->f10 < m->f4 && m->f1c > 0) {
        QEStartQuery(m, FIFOGetFirst(m->f14));
    }
}

#pragma thumb reset
