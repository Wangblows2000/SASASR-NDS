#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *f4;
} UnkG_02044b04;

extern UnkG_02044b04 data_02117838;
s32 func_02044f78(void *p, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);

s32 func_02044b04(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    return func_02044f78(data_02117838.f4, a, b, c, d, e, f);
}

#pragma thumb reset
