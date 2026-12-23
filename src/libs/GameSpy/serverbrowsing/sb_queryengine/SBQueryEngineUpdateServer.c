#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x14];
    u8 flags;
    u8 pad15[0xb];
    u32 f20;
    u32 pad24;
    u8 f28;
} UnkPkt_020b23e8;

typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[8];
    s32 f10;
    u8 f14[0xc];
} UnkMgr_020b23e8;

void QEStartQuery(UnkMgr_020b23e8 *m, UnkPkt_020b23e8 *p);
void FIFOAddFront(void *list, UnkPkt_020b23e8 *p);
void FIFOAddRear(void *list, UnkPkt_020b23e8 *p);

void SBQueryEngineUpdateServer(UnkMgr_020b23e8 *m, UnkPkt_020b23e8 *p, BOOL front, u32 kind, BOOL flag) {
    p->flags &= 0x43;
    p->f28 = 0;
    p->f20 = 0;
    if (kind == 2) {
        return;
    }
    if (kind == 0) {
        p->flags |= 4;
    } else if (kind == 1) {
        p->flags |= 8;
    } else if (kind == 2) {
        p->flags |= 0x20;
    } else {
        return;
    }
    if (flag && kind <= 1) {
        p->flags |= 0x80;
    }
    if (m->f10 < m->f4) {
        QEStartQuery(m, p);
    } else if (front) {
        FIFOAddFront(m->f14, p);
    } else {
        FIFOAddRear(m->f14, p);
    }
}

#pragma thumb reset
