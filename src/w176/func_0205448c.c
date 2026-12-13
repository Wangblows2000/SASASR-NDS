#include <nitro/types.h>

#pragma thumb on

void func_0206c358(void *o, s32 a, s32 b, s32 c);

void func_0205448c(u8 *o, s32 a, s32 b, s32 c, s32 e) {
    *(s32 *)(o + 0x28) = e;
    func_0206c358(o, a, b, c);
}

#pragma thumb reset
