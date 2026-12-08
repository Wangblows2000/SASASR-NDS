#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[4]; } Bytes_020b3b38;

void func_020b3b0c(u8 **dst, u32 v, u32 *cnt);

void func_020b3b38(u8 **dst, u32 v, u32 *cnt) {
    u32 x = (u8)(v >> 24) | ((v >> 8) & 0x0000ff00) | ((v << 8) & 0x00ff0000) | ((v << 24) & 0xff000000);
    u32 y = 0;
    y |= x << 24;
    y |= (x & 0x0000ff00) << 8;
    y |= (x & 0x00ff0000) >> 8;
    y |= (x & 0xff000000) >> 24;
    func_020b3b0c(dst, y, cnt);
}

#pragma thumb reset
