#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

u8 *get_targetip(u32 ip);
u8 *inq_arpcache(u8 *e);
void send_arprequest(u8 *e);
void send_ip(void *buf, s32 len, s32 a2, s32 a3, u32 ip, s32 proto);

void reply_icmp(u8 *ip, u8 *icmp, s32 len) {
    u8 *e = get_targetip(W41_IPADDR(ip, 0xc));
    u32 sum;
    if (e == 0) return;
    if (inq_arpcache(e) == 0) {
        send_arprequest(e);
        return;
    }
    icmp[0] = 0;
    sum = *(u16 *)(icmp + 2) + 8;
    *(u16 *)(icmp + 2) = sum + (sum >> 16);
    send_ip(icmp, len, 0, 0, W41_IPADDR(ip, 0xc), 1);
}

#pragma thumb reset
