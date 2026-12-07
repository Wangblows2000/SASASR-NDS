#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *f4;
} UnkG_02044a20;

extern UnkG_02044a20 data_02117838;
s32 func_02044d5c(void *p, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);

s32 func_02044a20(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    return func_02044d5c(data_02117838.f4, a, b, c, d, e, f);
}

#pragma thumb reset
