#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[4]; W41Sock *cur; } UnkStruct_02129724;
extern UnkStruct_02129724 data_02129724;
void func_020b9c5c(u8 *d, u32 l, W41Pcb *c);
void func_020b9bec(u8 *d, u32 l, W41Pcb *c);
s32 func_020beaac(u8 *d1, u32 l1, u8 *d2, u32 l2, W41Pcb *c);
s32 func_020bb8b0(u8 *d1, u32 l1, u8 *d2, u32 l2, W41Pcb *c);

s32 func_020bba04(u8 *d1, u32 l1, u8 *d2, u32 l2) {
    W41Pcb *c = data_02129724.cur->pcb;
    s32 r;
    if (c != 0) {
        if (c->type == 0xa) {
            if (l1 != 0) func_020b9c5c(d1, l1, c);
            if (l2 != 0) func_020b9c5c(d2, l2, c);
            r = l1 + l2;
        } else if (c->type == 0xb) {
            if (l1 != 0) func_020b9bec(d1, l1, c);
            if (l2 != 0) func_020b9bec(d2, l2, c);
            r = l1 + l2;
        } else if (c->pad9 != 0) {
            r = func_020beaac(d1, l1, d2, l2, c);
        } else {
            r = func_020bb8b0(d1, l1, d2, l2, c);
        }
        if (data_02121dd8.closed == 0) return r;
    }
    return 0;
}

#pragma thumb reset
