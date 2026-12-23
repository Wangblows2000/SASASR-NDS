#include <nitro/types.h>
#include <w55/netgrp.h>

#pragma thumb on

void NetSession_Join(UnkStruct_netgrp *p, u32 ch) {
    UnkStruct_netgrp_obj *obj = p->tab[ch];
    u32 i;
    u8 *m;
    for (i = 0; i < 3; i++) {
        if (i != 2) {
            MI_CpuFill8(obj->blk[i], 0, 0x40);
        }
    }
    obj->c0 = 0;
    obj->c1 = 0;
    obj->c1 = 1;
    p->active = 1;
    p->ch = ch;
    p->members |= 1 << ch;
    MIi_CpuCopy16(p->f58, p->e70[ch], 0x18);
    MI_CpuCopy8(p->f18, p->tab[ch]->blk[2], 0x40);
    p->arr3d8[p->ch] = p->f3e8;
    p->f3ec = 1;
    p->f3f0 = 0;
    m = NetEventQueue_New(p->q, 6, 1);
    m[0xc] = ch;
    NetEventQueue_Push(p->q, m);
    NetInfoRequests_ClearPlayer(p->f3f8, ch);
}

#pragma thumb reset
