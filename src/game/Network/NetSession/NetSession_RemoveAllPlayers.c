#include <nitro/types.h>
#include <w55/netgrp.h>

#pragma thumb on

static inline BOOL IsActive(UnkStruct_netgrp *p, u32 i) {
    if (i >= 4) {
        return FALSE;
    }
    return p->tab[i]->c1;
}

static inline void Remove(UnkStruct_netgrp *p, u8 i) {
    UnkStruct_netgrp_obj *obj = p->tab[i];
    u8 *m;
    if (!(i >= 4 ? 0 : obj->c1)) {
        return;
    }
    obj->c1 = 0;
    p->members &= ~(1 << i);
    if (i == p->ch) {
        p->active = 0;
        p->ch = 0;
        m = NetEventQueue_New(p->q, 10, 0);
    } else {
        m = NetEventQueue_New(p->q, 11, 1);
        m[0xc] = i;
    }
    NetEventQueue_Push(p->q, m);
    NetInfoRequests_ClearPlayer(p->f3f8, i);
}

void NetSession_RemoveAllPlayers(UnkStruct_netgrp *p) {
    u32 i;
    for (i = 0; i < 4; i++) {
        if (i != p->ch && IsActive(p, i)) {
            Remove(p, i);
        }
    }
    if (p->active) {
        Remove(p, p->ch);
    }
}

#pragma thumb reset
