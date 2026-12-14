#include <nitro/types.h>

typedef struct {
    u16 f0;
    u16 ipId;
    u8 pad4[0x4c];
    u32 myip;
} UnkNet_020b9a94;

extern UnkNet_020b9a94 data_02121dd8;

void func_020b99c0(u8 *pkt, u32 hlen, const void *data, u32 dlen, u32 dst, int frag);

#define HTONS_020b9a94(x) (u16)(((int)(x) >> 8) | ((int)(x) << 8))

#pragma thumb on
void func_020b9a94(u8 *pkt, u32 hlen, const u8 *data, u32 dlen, u32 dst, u8 proto)
{
    u16 off;
    const u8 *hp;
    u32 n;
    u16 id;

    pkt[-0x14] = 0x45;
    off = 0;
    pkt[-0x13] = off;
    data_02121dd8.ipId++;
    id = *(volatile u16 *)&data_02121dd8.ipId;
    *(u16 *)(pkt - 0x10) = HTONS_020b9a94(id);
    pkt[-0xc] = 0x80;
    pkt[-0xb] = proto;
    *(u16 *)(pkt - 8) = HTONS_020b9a94((u16)(data_02121dd8.myip >> 16));
    *(u16 *)(pkt - 6) = HTONS_020b9a94((u16)data_02121dd8.myip);
    *(u16 *)(pkt - 4) = HTONS_020b9a94((u16)(dst >> 16));
    *(u16 *)(pkt - 2) = HTONS_020b9a94((u16)dst);
    if (hlen > 1480) {
        hp = pkt;
        while (hlen > 1480) {
            func_020b99c0(pkt, 0, hp, 1480, dst, off | 0x2000);
            hp += 1480;
            hlen -= 1480;
            off += 185;
        }
        if (hlen != 0) {
            if (dlen != 0) {
                func_020b99c0(pkt, 0, hp, hlen, dst, off | 0x2000);
            } else {
                func_020b99c0(pkt, 0, hp, hlen, dst, off);
            }
            off += (u16)(hlen >> 3);
            hlen = 0;
        }
    }
    while (hlen + dlen > 1480) {
        n = 1480 - hlen;
        func_020b99c0(pkt, hlen, data, n, dst, off | 0x2000);
        data += n;
        dlen -= n;
        hlen = 0;
        off += 185;
    }
    if (hlen + dlen != 0) {
        func_020b99c0(pkt, hlen, data, dlen, dst, off);
    }
}
#pragma thumb reset
