// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
} UnkStruct_02077bf4;

void func_020b8ed8(UnkStruct_02077bf4 *a, s32 b, u64 ticks);

void func_02077bf4(void *unused, UnkStruct_02077bf4 *src, u32 x, u32 y, s32 *t) {
    UnkStruct_02077bf4 tmp = *src;
    u64 sum = 0;
    sum += ((u64)(s64)t[0] * 0x1ff6210ULL) >> 6;
    sum += ((u64)(s64)t[1] * 0x1ff6210ULL) >> 6;
    func_020b8ed8(&tmp, 1, sum);
}

#pragma thumb reset
