#include <nitro/types.h>

void func_020da3bc(const u32 *words, s32 n);
BOOL func_020da90c(u32 mode, u32 sub, BOOL force, BOOL alt);

#pragma thumb on
s32 func_020da428(u16 a, u16 b) {
    u32 words[2];

    words[0] = 0x03006000;
    func_020da3bc(words, 1);
    while (func_020da90c(0, 2, 0, 1) != 1) {
    }
    words[0] = 0x02006200 | (a & 0xff);
    words[1] = 0x01010000 | (b & 0xffff);
    func_020da3bc(words, 2);
    return 0;
}
#pragma thumb reset
