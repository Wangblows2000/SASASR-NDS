#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

W41Pcb *find_socket(u8 *ip, u8 *tcp);
void tcp_send_rst(u8 *ip, u8 *tcp, s32 len);
void OS_YieldThread(void);
void parse_mss(u8 *tcp, W41Pcb *c);
void tck_send_ack(W41Pcb *c, s32 mode);
void OS_WakeupThreadDirect(u32 t);

void dt_synack(u8 *ip, u8 *tcp, s32 len) {
    W41Pcb *c = find_socket(ip, tcp);
    if (c == 0 || c->type != 2) {
        tcp_send_rst(ip, tcp, len);
        return;
    }
    OS_YieldThread();
    c->rcvnxt = W41_IPADDR(tcp, 4) + 1;
    c->sndnxt = W41_IPADDR(tcp, 8);
    c->f38 = W41_SWAP16(*(u16 *)(tcp + 0xe));
    parse_mss(tcp, c);
    tck_send_ack(c, 2);
    c->type = 4;
    if (c->state == 1) {
        c->state = 0;
        OS_WakeupThreadDirect(c->owner);
    }
}

#pragma thumb reset
