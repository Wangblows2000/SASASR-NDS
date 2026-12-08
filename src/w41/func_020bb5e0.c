#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[4]; W41Sock *cur; } UnkStruct_02129724;
extern UnkStruct_02129724 data_02129724;
void func_020bebc4(W41Pcb *c);
u64 func_020d7dd8(void);
void func_020b9028(void);

void func_020bb5e0(void) {
    W41Pcb *c = data_02129724.cur->pcb;
    u32 t;
    if (c == 0) return;
    if (c->pad9 != 0) func_020bebc4(c);
    t = (u32)(func_020d7dd8() >> 16);
    while (data_02121dd8.poll() != 0 && c->type != 0 && (s32)((u32)(func_020d7dd8() >> 16) - t) < 0x27) {
        func_020b9028();
    }
    c->type = 0;
}

#pragma thumb reset
