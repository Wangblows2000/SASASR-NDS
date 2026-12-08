// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

void func_020e12e0(void *dst, int v, u32 n);
void func_020e1294(void *dst, const void *src, u32 n);

#define SWAP16(v) (u16)((u8)((v) >> 8) | (0xff00 & ((v) << 8)))

u8 *func_02079a38(u8 *p, int tag, const void *src, u32 n) {
    u32 pad;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    *(u16 *)p = SWAP16((u16)tag);
    pad = ((n + 11) & ~7) - 4;
    *(u16 *)(p + 2) = SWAP16((u16)n);
    p += 4;
    func_020e12e0(p, 0, pad);
    func_020e1294(p, src, n);
    p += pad;
    return p;
}

#pragma thumb reset
