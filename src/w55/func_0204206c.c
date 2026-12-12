#include <nitro/types.h>
#include <w55/netgrp.h>

#pragma thumb on

void func_0204206c(UnkStruct_netgrp *p, u32 ch) {
    UnkStruct_netgrp_obj *obj = p->tab[ch];
    u32 i;
    u8 *m;
    for (i = 0; i < 3; i++) {
        if (i != 2) {
            func_020d5174(obj->blk[i], 0, 0x40);
        }
    }
    obj->c0 = 0;
    obj->c1 = 0;
    obj->c1 = 1;
    p->active = 1;
    p->ch = ch;
    p->members |= 1 << ch;
    func_020d5058(p->f58, p->e70[ch], 0x18);
    func_020d5208(p->f18, p->tab[ch]->blk[2], 0x40);
    p->arr3d8[p->ch] = p->f3e8;
    p->f3ec = 1;
    p->f3f0 = 0;
    m = func_0204042c(p->q, 6, 1);
    m[0xc] = ch;
    func_02040484(p->q, m);
    func_02042a08(p->f3f8, ch);
}

#pragma thumb reset
