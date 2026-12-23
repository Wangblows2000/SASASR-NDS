#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x15];
    u8 flags;
    u8 pad16[6];
    u32 time;
} UnkPkt_020b26e8;

typedef struct UnkMgr_020b26e8 {
    u8 pad[8];
    UnkPkt_020b26e8 *head;
    u8 padc[0x38];
    void (*cb)(struct UnkMgr_020b26e8 *m, s32 ev, UnkPkt_020b26e8 *p, void *arg);
    void *arg;
} UnkMgr_020b26e8;

u32 current_time(void);
void *FIFOGetFirst(void *list);

void TimeoutOldQueries(UnkMgr_020b26e8 *m) {
    u32 now = current_time();
    UnkPkt_020b26e8 *p;
    for (p = m->head; p != 0; p = m->head) {
        if (now <= p->time + 2500) {
            return;
        }
        p->flags |= 0x10;
        m->head->time = 2500;
        m->head->flags &= 0xd3;
        m->cb(m, 1, m->head, m->arg);
        FIFOGetFirst(&m->head);
    }
}

#pragma thumb reset
