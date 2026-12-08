#include <nitro/types.h>

#pragma thumb on

void func_020d5040(u32 v, void *p, u32 n);
BOOL func_020749d4(void *info);
u8 *func_020744f0(void *info);
void func_020d5208(const void *src, void *dst, u32 n);

s32 func_02074854(u8 *buf) {
    u8 info[0x14];
    s32 i;
    u8 *src;
    func_020d5040(0, buf, 0x400);
    for (i = 0; i < 3; i++) {
        buf[i * 0x100 + 0xe7] = 0xff;
    }
    func_020749d4(info);
    src = func_020744f0(info);
    for (i = 0; i < 2; i++) {
        func_020d5208(src, buf + i * 0x100 + 0xf0, 0xe);
    }
    return 0;
}

#pragma thumb reset
