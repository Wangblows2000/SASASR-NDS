#include <nitro/types.h>

#pragma thumb on

#define W68_HTONS(x) ((((u16)(x)) >> 8) | (((u16)(x)) << 8))

typedef struct {
    u8 vhl;
    u8 tos;
    u16 len;
    u16 id;
    u16 frag;
    u8 ttl;
    u8 proto;
    u16 csum;
} W68IpHdr;

typedef struct {
    u8 pad0[0x50];
    u32 myip;
} W68NetSt2;

extern W68NetSt2 wfailed;
extern u8 kSnapHeader_network[];
extern u8 CPSMyMac[];

u16 calc_checksum(void *p, int n);
void send_ether(void *ip, int hlen, const void *data, int dlen, u32 dst, u32 type);
BOOL is_multicast(u32 ip);
void MI_CpuCopy(const void *src, void *dst, u32 n);
int OS_DisableInterrupts(void);
void OS_RestoreInterrupts(int en);
void put_in_buffer(const u8 *dst, const u8 *src, const u8 *hdr, u32 len, const void *extra, u32 extralen);

void send_ip_frag(u8 *pkt, int hlen, const void *data, int dlen, u32 dst, int frag) {
    int en;
    u16 sum;
    ((W68IpHdr *)(pkt - 0x14))->len = W68_HTONS(hlen + 0x14 + dlen);
    ((W68IpHdr *)(pkt - 0x14))->frag = W68_HTONS(frag);
    ((W68IpHdr *)(pkt - 0x14))->csum = 0;
    sum = calc_checksum(pkt - 0x14, 0x14);
    ((W68IpHdr *)(pkt - 0x14))->csum = W68_HTONS(sum);
    if (dst != 0x7f000001 && dst != wfailed.myip) {
        send_ether(pkt - 0x14, hlen + 0x14, data, dlen, dst, 0x800);
    }
    if (dst == 0x7f000001 || dst == wfailed.myip || is_multicast(dst)) {
        MI_CpuCopy(kSnapHeader_network, pkt - 0x1c, 8);
        en = OS_DisableInterrupts();
        put_in_buffer(CPSMyMac, CPSMyMac, pkt - 0x1c, hlen + 0x1c, data, dlen);
        OS_RestoreInterrupts(en);
    }
}

#pragma thumb reset
