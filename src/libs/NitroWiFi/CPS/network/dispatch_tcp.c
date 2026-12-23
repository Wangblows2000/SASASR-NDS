#include <nitro/types.h>

#pragma thumb on

s32 check_tcpudpsum(u8 *p, u32 len, u8 *ip, s32 proto);
void dt_syn(u8 *ip, u8 *tcp, u32 len);
void dt_synack(u8 *ip, u8 *tcp, u32 len);
void dt_ack(u8 *ip, u8 *tcp, u32 len);
void dt_fin(u8 *ip, u8 *tcp, u32 len);
void dt_rst(u8 *ip, u8 *tcp);
void tcp_send_rst(u8 *ip, u8 *tcp, u32 len);

void dispatch_tcp(u8 *ip, u8 *tcp, u32 len) {
    u8 fl;
    if (len < 20) return;
    if ((tcp[12] & 0xf0) < 0x50) return;
    if (len < ((u32)(tcp[12] & 0xf0) >> 2)) return;
    if (check_tcpudpsum(tcp, len, ip, 6) != 0) return;
    len -= (u32)(tcp[12] & 0xf0) >> 2;
    fl = tcp[13];
    switch (fl & 0x17) {
    case 2:
        if (fl & 0x28) return;
        dt_syn(ip, tcp, len);
        return;
    case 0x12:
        if (fl & 0x28) return;
        dt_synack(ip, tcp, len);
        return;
    case 0x10:
    case 0x11:
        dt_ack(ip, tcp, len);
        return;
    case 1:
        dt_fin(ip, tcp, len);
        return;
    default:
        if (fl & 4) {
            dt_rst(ip, tcp);
            return;
        }
        tcp_send_rst(ip, tcp, len);
        return;
    }
}

#pragma thumb reset
