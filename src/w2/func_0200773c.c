#include <nitro/types.h>

extern u8 data_02118c0c[];
void func_02064c18(void *a, u32 b, u32 c);
void func_02064ac0(void *a, u32 b, u32 c, u32 d, s32 e, s32 f);

#pragma thumb on
void func_0200773c(void) {
    void *p = data_02118c0c;
    func_02064c18(p, 0xa85c06c6, 0x1d824f6e);
    func_02064ac0(p, 0x0a443f70, 0x3e3460a8, 0xf5fda6b0, 0, 1);
}
#pragma thumb reset
