#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

u32 func_020b9360(u8 *p, u32 len);
s32 func_020ba2dc(u32 src, u32 dst);
void func_020ba230(u8 *ip, u8 *icmp, u32 len);
void func_020ba1b0(u8 *ip, u8 *icmp, u32 len);

void func_020ba318(u8 *ip, u8 *icmp, u32 len) {
    if (len < 8) return;
    if (func_020b9360(icmp, len) != 0xffff) return;
    if (func_020ba2dc(W41_IPADDR(ip, 0xc), W41_IPADDR(ip, 0x10)) == 0) return;
    switch (icmp[0]) {
    case 0:
        func_020ba230(ip, icmp, len);
        break;
    case 8:
        func_020ba1b0(ip, icmp, len);
        break;
    }
}

#pragma thumb reset
