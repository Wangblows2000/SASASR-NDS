#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

extern u8 data_02113760[];
void func_020d5174(void *dst, u32 v, u32 n);

u8 *func_020bbf54(u8 *buf, s32 type) {
    func_020d5174(buf, 0, 0xec);
    *(u16 *)(buf + 0) = 0x101;
    buf[2] = 6;
    *(u16 *)(buf + 4) = W41_SWAP16((u16)(data_02121dd8.xid >> 16));
    *(u16 *)(buf + 6) = W41_SWAP16((u16)data_02121dd8.xid);
    *(u16 *)(buf + 0xc) = W41_SWAP16((u16)(data_02121dd8.ip >> 16));
    *(u16 *)(buf + 0xe) = W41_SWAP16((u16)data_02121dd8.ip);
    func_020d5368(data_02121e40, buf + 0x1c, 6);
    *(u16 *)(buf + 0xec) = 0x8263;
    *(u16 *)(buf + 0xee) = 0x6353;
    *(u16 *)(buf + 0xf0) = 0x135;
    buf[0xf2] = type;
    buf[0xf3] = 0x3d;
    buf[0xf4] = 7;
    buf[0xf5] = 1;
    func_020d5368(data_02121e40, buf + 0xf6, 6);
    buf[0xfc] = 0xc;
    buf[0xfd] = 0xa;
    func_020d5368(data_02113760, buf + 0xfe, 10);
    buf[0x108] = 0x37;
    buf[0x109] = 3;
    buf[0x10a] = 1;
    buf[0x10b] = 3;
    buf[0x10c] = 6;
    return buf + 0x10d;
}

#pragma thumb reset
