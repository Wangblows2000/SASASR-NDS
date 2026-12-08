#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

u8 *func_020b93e0(u32 ip);
u8 *func_020b96c8(u8 *e);
void func_020b974c(u8 *e);
void func_020b9a94(void *buf, s32 len, s32 a2, s32 a3, u32 ip, s32 proto);

void func_020ba1b0(u8 *ip, u8 *icmp, s32 len) {
    u8 *e = func_020b93e0(W41_IPADDR(ip, 0xc));
    u32 sum;
    if (e == 0) return;
    if (func_020b96c8(e) == 0) {
        func_020b974c(e);
        return;
    }
    icmp[0] = 0;
    sum = *(u16 *)(icmp + 2) + 8;
    *(u16 *)(icmp + 2) = sum + (sum >> 16);
    func_020b9a94(icmp, len, 0, 0, W41_IPADDR(ip, 0xc), 1);
}

#pragma thumb reset
