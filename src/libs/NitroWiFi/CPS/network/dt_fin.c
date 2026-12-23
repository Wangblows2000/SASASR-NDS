#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

W41Pcb *find_socket(u8 *ip, u8 *tcp);
s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
void tck_send_ack(W41Pcb *c, s32 mode);
void tck_send_finack(W41Pcb *c);
void tcp_send_rst(u8 *ip, u8 *tcp, s32 len);
void OS_WakeupThreadDirect(u32 t);

void dt_fin(u8 *ip, u8 *tcp, s32 len) {
    W41Pcb *c = find_socket(ip, tcp);
    s32 en;
    if (c == 0) return;
    en = OS_DisableInterrupts();
    switch (c->type) {
    case 7:
        c->rcvnxt++;
        c->type = 9;
        OS_RestoreInterrupts(en);
        tck_send_ack(c, 2);
        return;
    case 8:
        c->rcvnxt++;
        OS_RestoreInterrupts(en);
        tck_send_ack(c, 2);
        c->type = 0;
        if (c->state == 2) {
            c->state = 0;
            OS_WakeupThreadDirect(c->owner);
        }
        return;
    case 4:
        c->rcvnxt++;
        c->type = 6;
        OS_RestoreInterrupts(en);
        tck_send_finack(c);
        return;
    default:
        OS_RestoreInterrupts(en);
        tcp_send_rst(ip, tcp, len);
        return;
    }
}

#pragma thumb reset
