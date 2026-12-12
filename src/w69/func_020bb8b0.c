#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

u64 func_020d7dd8(void);
void func_020b9028(void);
u32 func_020bb88c(u8 *d1, u32 l1, u8 *d2, u32 l2, W41Pcb *c, s32 flag);

#define TICK16() ((u32)(func_020d7dd8() >> 16))

u32 func_020bb8b0(u8 *d1, u32 l1, u8 *d2, u32 l2, W41Pcb *c) {
    u32 total;
    s32 flag;
    u32 base;
    u32 t0;
    u32 t;
    u32 n;
    total = 0;
    c->f40 = 0;
    flag = 0;
    t0 = TICK16();
    while (data_02121dd8.poll() != 0 && l1 != 0 && c->type == 4 && (s32)(TICK16() - t0) < 0x9f) {
        base = c->ack;
        func_020bb88c(d1, l1, d2, l2, c, flag);
        t = TICK16();
        do {
            func_020b9028();
        } while (data_02121dd8.poll() != 0 && c->type == 4 && c->ack != c->sndnxt &&
                 (s32)(TICK16() - t) < 0xf && (flag == 0 || c->f38 == 0));
        n = c->sndnxt - base;
        if (n > c->ack - base) n = 0;
        total += n;
        if (n != 0) t0 = TICK16();
        c->ack = c->sndnxt;
        if (c->type == 4 && c->f38 == 0 && n == 0) {
            if (flag == 0) {
                t = TICK16();
                while (data_02121dd8.poll() != 0 && (s32)(TICK16() - t) < 0xf) {
                    func_020b9028();
                    if (c->f38 != 0) break;
                }
                if (c->f38 == 0) flag = 1;
            }
        } else {
            flag = 0;
        }
        if (n >= l1) {
            d1 = d2 + (n - l1);
            l1 = l2 - (n - l1);
            d2 = 0;
            l2 = 0;
        } else {
            d1 += n;
            l1 -= n;
        }
    }
    return total;
}

#pragma thumb reset
