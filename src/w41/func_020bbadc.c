#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[4]; W41Sock *cur; } UnkStruct_02129724;
extern UnkStruct_02129724 data_02129724;
void func_020ba5bc(W41Pcb *c, s32 mode);
s32 func_020bea4c(W41Pcb *c);

s32 func_020bbadc(void) {
    W41Pcb *c = data_02129724.cur->pcb;
    if (c != 0) {
        if (c->type == 4) func_020ba5bc(c, 1);
        if (c->pad9 != 0) return func_020bea4c(c);
        if (c->got == 0 && c->type != 4 && (u8)(c->type + 246) > 1U) return -1;
        return c->got;
    }
    return 0;
}

#pragma thumb reset
