#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

void func_020b94b0(u8 *buf, s32 len, s32 a2, s32 a3);

void func_020ba064(u8 *p) {
    *(u16 *)(p + 6) = 0x200;
    func_020d5368(p + 8, p + 0x12, 10);
    func_020d5368(data_02121e40, p + 8, 6);
    *(u16 *)(p + 0xe) = W41_SWAP16((u16)(data_02121dd8.ip >> 16));
    *(u16 *)(p + 0x10) = W41_SWAP16((u16)data_02121dd8.ip);
    func_020d5368(p + 0x12, p - 0xe, 6);
    func_020d5368(data_02121e40, p - 8, 6);
    func_020b94b0(p - 0xe, 0x2a, 0, 0);
}

#pragma thumb reset
