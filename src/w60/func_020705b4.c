#include <nitro/types.h>
#include <w60/blk10.h>

#pragma thumb on

extern u8 data_020fe0ec[];
extern u32 data_020fab40[];
u64 func_020d7dd8(void);
u64 func_020e7ef4(u64 a, u64 b);
s8 func_02070914(void);
void func_020b50a8(void *a, void *b, u32 c);
s32 func_020706a4(W60Blk10 *o, s32 st);

s32 func_020705b4(W60Blk10 *o) {
    u64 ms = func_020e7ef4((func_020d7dd8() - o->tick) << 6, 0x82ea);

    if (ms >= o->timeout || o->slot[o->idx].lo == 1) {
        o->slot[o->idx].lo = 0;
        o->idx++;
        if (o->cnt <= o->idx) {
            o->round++;
            o->idx = 0;
            o->sel = func_02070914();
        }
        if (o->sel < 0) {
            o->round = 0;
            return func_020706a4(o, 5);
        }
        o->tick = func_020d7dd8();
        func_020b50a8(data_020fe0ec, o->slot[o->idx].data, 0x300000 | data_020fab40[o->sel]);
    }
    return 5;
}

#pragma thumb reset
