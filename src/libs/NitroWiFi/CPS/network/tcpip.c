#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

u8 *receive_packet(u32 *len);
void dispatch_ip(u8 *p, u32 len);
void dispatch_arp(u8 *p, u32 len);
void throw_packet(void);

void tcpip(void) {
    u32 len;
    u8 *p;
    for (;;) {
        p = receive_packet(&len);
        if (len > 0x22) {
            switch (W41_SWAP16(*(u16 *)(p + 0xc))) {
            case 0x800:
                dispatch_ip(p + 14, len - 14);
                break;
            case 0x806:
                dispatch_arp(p + 14, len - 14);
                break;
            }
        }
        throw_packet();
    }
}

#pragma thumb reset
