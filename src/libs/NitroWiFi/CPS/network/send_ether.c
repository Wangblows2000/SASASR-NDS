#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

s32 is_multicast(u32 ip);
u8 *get_targetip(u32 ip);
u8 *inq_arpcache(u8 *e);
u8 *arprequest(u8 *e);
void send_packet(u8 *buf, s32 len, s32 a2, s32 a3);

void send_ether(u8 *buf, s32 len, s32 a2, s32 a3, u32 ip, u16 type) {
    u8 *mac;
    *(u16 *)(buf - 2) = W41_SWAP16(type);
    if (is_multicast(ip) == 0) {
        ip = (u32)get_targetip(ip);
        if (ip == 0) return;
        mac = inq_arpcache((u8 *)ip);
        if (mac == 0) mac = arprequest((u8 *)ip);
        if (mac == 0) return;
        MI_CpuCopy(mac, buf - 14, 6);
    } else {
        buf[-14] = 1;
        buf[-13] = 0;
        buf[-12] = 0x5e;
        buf[-11] = (ip >> 16) & 0x7f;
        buf[-10] = ip >> 8;
        buf[-9] = ip;
    }
    MI_CpuCopy(CPSMyMac, buf - 8, 6);
    buf -= 14;
    len += 14;
    send_packet(buf, len, a2, a3);
}

#pragma thumb reset
