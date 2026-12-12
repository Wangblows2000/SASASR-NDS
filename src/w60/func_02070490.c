#include <nitro/types.h>
#include <w60/blk10.h>

#pragma thumb on

u64 func_020d7dd8(void);
u64 func_020e7ef4(u64 a, u64 b);
u32 func_020b5468(void);
void func_020b50a8(void *a, void *b, u32 c);
s32 func_020706a4(W60Blk10 *o, s32 st);

s32 func_02070490(W60Blk10 *o) {
    u64 ms = func_020e7ef4((func_020d7dd8() - o->tick) << 6, 0x82ea);

    if (ms >= o->timeout || o->flags[o->idx].flag == 1) {
        o->flags[o->idx].flag = 1;
        for (; o->idx < o->n; o->idx++) {
            if (!o->flags[o->idx].flag) {
                break;
            }
        }
        if (o->n <= o->idx) {
            o->idx = 0;
            return func_020706a4(o, 4);
        } else {
            BOOL ok = TRUE;
            u16 bit = 1 << (o->ent[o->idx].f36 - 1);
            if (!(func_020b5468() & bit)) {
                ok = FALSE;
            }
            if (ok == TRUE) {
                o->tick = func_020d7dd8();
                func_020b50a8(o->ent[o->idx].f4, o->ent[o->idx].fc, (u16)(0x300000 | (o->ent[o->idx].f36 - 1)));
            } else {
                o->flags[o->idx].flag = 1;
            }
        }
    }
    return 4;
}

#pragma thumb reset
