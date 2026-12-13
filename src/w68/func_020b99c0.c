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

extern W68NetSt2 data_02121dd8;
extern u8 data_02113754[];
extern u8 data_02121e40[];

u16 func_020b9360(void *p, int n);
void func_020b9920(void *ip, int hlen, const void *data, int dlen, u32 dst, u32 type);
BOOL func_020b9420(u32 ip);
void func_020d5368(const void *src, void *dst, u32 n);
int func_020d83fc(void);
void func_020d8410(int en);
void func_020b94e8(const u8 *dst, const u8 *src, const u8 *hdr, u32 len, const void *extra, u32 extralen);

void func_020b99c0(u8 *pkt, int hlen, const void *data, int dlen, u32 dst, int frag) {
    int en;
    u16 sum;
    ((W68IpHdr *)(pkt - 0x14))->len = W68_HTONS(hlen + 0x14 + dlen);
    ((W68IpHdr *)(pkt - 0x14))->frag = W68_HTONS(frag);
    ((W68IpHdr *)(pkt - 0x14))->csum = 0;
    sum = func_020b9360(pkt - 0x14, 0x14);
    ((W68IpHdr *)(pkt - 0x14))->csum = W68_HTONS(sum);
    if (dst != 0x7f000001 && dst != data_02121dd8.myip) {
        func_020b9920(pkt - 0x14, hlen + 0x14, data, dlen, dst, 0x800);
    }
    if (dst == 0x7f000001 || dst == data_02121dd8.myip || func_020b9420(dst)) {
        func_020d5368(data_02113754, pkt - 0x1c, 8);
        en = func_020d83fc();
        func_020b94e8(data_02121e40, data_02121e40, pkt - 0x1c, hlen + 0x1c, data, dlen);
        func_020d8410(en);
    }
}

#pragma thumb reset
