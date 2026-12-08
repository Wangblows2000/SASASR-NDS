#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[4]; W41Sock *cur; } UnkStruct_02129724;
extern UnkStruct_02129724 data_02129724;
u32 func_020bba04(u8 *d1, u32 l1, u8 *d2, u32 l2);
void func_020d5658(const void *src, void *dst, u32 n);

u32 func_020bba84(u8 *d, u32 len) {
    W41Pcb *c = data_02129724.cur->pcb;
    u32 n;
    if (c != 0) {
        if (c->pendlen != 0) {
            n = func_020bba04(c->pend, c->pendlen, d, len);
            if (n < c->pendlen) {
                func_020d5658(c->pend + n, c->pend, c->pendlen - n);
                c->pendlen -= n;
                return 0;
            }
            n -= c->pendlen;
            c->pendlen = 0;
            return n;
        }
        return func_020bba04(d, len, 0, 0);
    }
    return 0;
}

#pragma thumb reset
