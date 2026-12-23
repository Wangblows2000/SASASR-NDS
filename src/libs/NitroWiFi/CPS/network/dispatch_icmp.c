#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

u32 calc_checksum(u8 *p, u32 len);
s32 valid_IP(u32 src, u32 dst);
void process_icmp_reply(u8 *ip, u8 *icmp, u32 len);
void reply_icmp(u8 *ip, u8 *icmp, u32 len);

void dispatch_icmp(u8 *ip, u8 *icmp, u32 len) {
    if (len < 8) return;
    if (calc_checksum(icmp, len) != 0xffff) return;
    if (valid_IP(W41_IPADDR(ip, 0xc), W41_IPADDR(ip, 0x10)) == 0) return;
    switch (icmp[0]) {
    case 0:
        process_icmp_reply(ip, icmp, len);
        break;
    case 8:
        reply_icmp(ip, icmp, len);
        break;
    }
}

#pragma thumb reset
