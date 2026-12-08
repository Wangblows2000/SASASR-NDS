#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

u32 func_020d7dd8(void);
void func_020bbe74(void);
void func_020ba580(W41Pcb *c, s32 flags);

void func_020ba5bc(W41Pcb *c, s32 mode) {
    if (mode != 2) {
        if (c->f28 == c->rcvnxt && c->wnd == (u16)(c->cap - c->got)) return;
        if (mode != 1) {
            c->retry++;
            if (c->retry < 2 && func_020d7dd8() - c->time < 0x1991b) {
                func_020bbe74();
                return;
            }
        }
    }
    func_020ba580(c, 0x10);
}

#pragma thumb reset
