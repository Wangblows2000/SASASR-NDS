#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

extern void func_0203a4f8(UnkStruct_Handle4 a, u32 b, u32 c, s32 d, s32 e, u32 f, u32 g);

void func_0203a4d0(UnkStruct_Handle4 a, u32 b, u32 c, u32 d, u32 e) {
    func_0203a4f8(a, b, c, -1, -1, d, e);
}

#pragma thumb reset
