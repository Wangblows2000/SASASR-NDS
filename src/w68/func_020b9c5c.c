#include <nitro/types.h>

#pragma thumb on

#define W68_HTONS(x) ((((u16)(x)) >> 8) | (((u16)(x)) << 8))
static inline u16 W68_Htons(u16 x) {
    return (u16)((x >> 8) | (x << 8));
}

typedef struct {
    u8 pad0[0x50];
    u32 myip;
} W68NetSt4;

typedef struct {
    u8 pad0[0xa];
    u16 sport;
    u8 padc[0x18 - 0xc];
    u16 dport;
    u8 pad1a[2];
    u32 dst;
    u8 pad20[0x58 - 0x20];
    u8 *buf;
} W68Sock12;

typedef struct {
    u16 sport;
    u16 dport;
    u16 len;
    u16 csum;
} W68UdpHdr;

extern W68NetSt4 data_02121dd8;

u32 func_020b9290(const void *p, int n, u32 sum);
u16 func_020b9350(u16 sum);
void func_020b9a94(u8 *pkt, u32 hlen, const void *data, u32 dlen, u32 dst, u8 proto);

void func_020b9c5c(const void *data, int len, W68Sock12 *s) {
    u8 *buf = s->buf;
    u8 *udp = buf + 0x22;
    u16 sum;
    *(u16 *)(udp - 0xc) = W68_HTONS(data_02121dd8.myip >> 16);
    *(u16 *)(udp - 0xa) = W68_HTONS(data_02121dd8.myip);
    *(u16 *)(udp - 8) = W68_HTONS(s->dst >> 16);
    *(u16 *)(udp - 6) = W68_HTONS(s->dst);
    *(u16 *)(udp - 4) = 0x1100;
    ((W68UdpHdr *)udp)->len = W68_Htons(len + 8);
    *(u16 *)(udp - 2) = ((W68UdpHdr *)udp)->len;
    ((W68UdpHdr *)udp)->dport = W68_Htons(s->dport);
    ((W68UdpHdr *)(buf + 0x22))->sport = W68_Htons(s->sport);
    ((W68UdpHdr *)udp)->csum = 0;
    sum = func_020b9350(func_020b9290(data, len, func_020b9290(udp - 0xc, 0x14, 0)));
    ((W68UdpHdr *)udp)->csum = W68_HTONS(sum);
    func_020b9a94(udp, 8, data, len, s->dst, 0x11);
}

#pragma thumb reset
