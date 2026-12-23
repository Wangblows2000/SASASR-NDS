// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

#define SWAP16(x) ((u16)((u8)((u16)(x) >> 8) | (((u16)(x) << 8) & 0xff00)))

void RakuRaku_AesKeyWrap(u8 *dst, u8 *src, s32 len, s32 key, s32 n);
void memcpy(u8 *dst, u8 *src, s32 len);

s32 RakuRaku_MakePacket(u8 *pkt, s32 cmd, u8 *hdr, s32 len, s32 key) {
    u8 *p;
    u8 *s;
    s32 sum = 0;

    p = pkt;
    hdr[0] = 0; hdr[1] = 0; hdr[2] = 0; hdr[3] = 0;
    hdr[4] = 0; hdr[5] = 0; hdr[6] = 0; hdr[7] = 0;
    *(u16 *)hdr = SWAP16(len - 8);
    if (key != 0) {
        RakuRaku_AesKeyWrap(pkt + 6, hdr, len, key, 0x10);
        len += 8;
    } else {
        memcpy(pkt + 6, hdr, len);
    }
    pkt[0] = 0; pkt[1] = 0; pkt[2] = 0;
    pkt[3] = 0; pkt[4] = 0; pkt[5] = 0;
    *(u16 *)pkt = SWAP16(cmd);
    *(u16 *)(pkt + 2) = SWAP16(len);
    p += 6;
    p += len;
    for (s = pkt; s < p; s++) {
        sum += *s;
    }
    *(u16 *)p = SWAP16(sum);
    p += 2;
    return p - pkt;
}

#pragma thumb reset
