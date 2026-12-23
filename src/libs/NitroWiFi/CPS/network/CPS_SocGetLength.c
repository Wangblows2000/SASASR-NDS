#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[4]; W41Sock *cur; } UnkStruct_02129724;
extern UnkStruct_02129724 OSi_ThreadInfo;
void tck_send_ack(W41Pcb *c, s32 mode);
s32 CPSi_SslGetLength(W41Pcb *c);

s32 CPS_SocGetLength(void) {
    W41Pcb *c = OSi_ThreadInfo.cur->pcb;
    if (c != 0) {
        if (c->type == 4) tck_send_ack(c, 1);
        if (c->pad9 != 0) return CPSi_SslGetLength(c);
        if (c->got == 0 && c->type != 4 && (u8)(c->type + 246) > 1U) return -1;
        return c->got;
    }
    return 0;
}

#pragma thumb reset
