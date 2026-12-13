#include <nitro/types.h>
extern u8 data_020fe2e0[];
void func_020c5000(void *p, s32 a, s32 b, s32 c, s32 d, void *e, s32 f);
#pragma thumb on
void func_020c50c8(void *p, s32 a, s32 b, s32 c, s32 d) {
    func_020c5000(p, a, b, c, d, data_020fe2e0, b);
}
#pragma thumb reset
