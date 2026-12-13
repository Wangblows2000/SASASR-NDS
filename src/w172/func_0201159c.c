#include <nitro/types.h>

typedef struct { s32 w[9]; } Blk_0201159c;

#pragma thumb on
Blk_0201159c *func_0201159c(Blk_0201159c *d, const Blk_0201159c *s)
{
    *d = *s;
    return d;
}
#pragma thumb reset
