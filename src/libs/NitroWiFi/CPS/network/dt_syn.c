#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

s32 valid_IP(u32 src, u32 dst);
BOOL find_specific_socket(u8 *ip, u8 *tcp, s32 len);
W41Pcb *check_listener(u8 *ip, u8 *tcp);
void dt_syn_LISTEN(u8 *ip, u8 *tcp, W41Pcb *c);
void OS_YieldThread(void);

void dt_syn(u8 *ip, u8 *tcp, s32 len) {
    W41Pcb *c;
    if (valid_IP(W41_IPADDR(ip, 0xc), W41_IPADDR(ip, 0x10)) == 0) return;
    if (find_specific_socket(ip, tcp, len)) return;
    c = check_listener(ip, tcp);
    if (c != 0) {
        dt_syn_LISTEN(ip, tcp, c);
        return;
    }
    OS_YieldThread();
    c = check_listener(ip, tcp);
    if (c != 0) dt_syn_LISTEN(ip, tcp, c);
}

#pragma thumb reset
