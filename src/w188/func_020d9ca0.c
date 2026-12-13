#include <nitro/types.h>
#include <w188/tp.h>

void func_020d87bc(void);
BOOL func_020d88b8(u32 tag, u32 flag);
void func_020d886c(u32 tag, void (*cb)(u32, u32, BOOL));
void func_020d9b34(u32 tag, u32 data, BOOL err);

#pragma thumb on
void func_020d9ca0(void) {
    W188TpState *st = &data_0212b6a4;
    if (st->init) {
        return;
    }
    st->init = 1;
    func_020d87bc();
    st->idx = 0;
    st->cb = NULL;
    st->buf = NULL;
    st->state = 0;
    st->calibOn = 0;
    st->busy = 0;
    st->err = 0;
    while (!func_020d88b8(6, 1)) {
    }
    func_020d886c(6, func_020d9b34);
}
#pragma thumb reset
