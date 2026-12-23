#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

u32 get_seqno(void);
u64 OS_GetTick(void);
void tcp_send_handshake(W41Pcb *c, s32 flags);
s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
void OS_SleepThread(void *q);

BOOL CPSi_TcpConnectRaw(W41Pcb *c) {
    u32 iss = get_seqno();
    u32 i;
    s32 en;
    for (i = 0; i < 3; i++) {
        c->ack = iss;
        c->type = 2;
        c->iss = (u32)(OS_GetTick() >> 16);
        tcp_send_handshake(c, 2);
        en = OS_DisableInterrupts();
        if (c->type == 2 && wfailed.ip != 0) {
            c->state = 1;
            OS_SleepThread(0);
        }
        OS_RestoreInterrupts(en);
        if (c->type == 4) return FALSE;
        if (wfailed.ip == 0) break;
    }
    return TRUE;
}

#pragma thumb reset
