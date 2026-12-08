#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

s32 func_020b9420(u32 ip);
u8 *func_020b93e0(u32 ip);
u8 *func_020b96c8(u8 *e);
u8 *func_020b97f0(u8 *e);
void func_020b94b0(u8 *buf, s32 len, s32 a2, s32 a3);

void func_020b9920(u8 *buf, s32 len, s32 a2, s32 a3, u32 ip, u16 type) {
    u8 *mac;
    *(u16 *)(buf - 2) = W41_SWAP16(type);
    if (func_020b9420(ip) == 0) {
        ip = (u32)func_020b93e0(ip);
        if (ip == 0) return;
        mac = func_020b96c8((u8 *)ip);
        if (mac == 0) mac = func_020b97f0((u8 *)ip);
        if (mac == 0) return;
        func_020d5368(mac, buf - 14, 6);
    } else {
        buf[-14] = 1;
        buf[-13] = 0;
        buf[-12] = 0x5e;
        buf[-11] = (ip >> 16) & 0x7f;
        buf[-10] = ip >> 8;
        buf[-9] = ip;
    }
    func_020d5368(data_02121e40, buf - 8, 6);
    buf -= 14;
    len += 14;
    func_020b94b0(buf, len, a2, a3);
}

#pragma thumb reset
