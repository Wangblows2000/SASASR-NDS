#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

void send_packet(u8 *buf, s32 len, s32 a2, s32 a3);

void reply_arp(u8 *p) {
    *(u16 *)(p + 6) = 0x200;
    MI_CpuCopy(p + 8, p + 0x12, 10);
    MI_CpuCopy(CPSMyMac, p + 8, 6);
    *(u16 *)(p + 0xe) = W41_SWAP16((u16)(wfailed.ip >> 16));
    *(u16 *)(p + 0x10) = W41_SWAP16((u16)wfailed.ip);
    MI_CpuCopy(p + 0x12, p - 0xe, 6);
    MI_CpuCopy(CPSMyMac, p - 8, 6);
    send_packet(p - 0xe, 0x2a, 0, 0);
}

#pragma thumb reset
