#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

static inline W43Mtx22 *GetCurMtx(void) {
    if (data_0212513c.flag) {
        data_02113a38.tx = data_021252cc[data_0212513c.idx].tx;
        data_02113a38.ty = data_021252cc[data_0212513c.idx].ty;
        return &data_02113a40;
    }
    return &data_021252cc[data_0212513c.idx];
}

void func_020c211c(void *o, u32 p) {
    W43RndCb *cb = data_0212513c.rnd->cb;
    if (cb->draw != 0) {
        cb->draw(data_0212513c.rnd, cb, p, GetCurMtx());
    }
}

#pragma thumb reset
