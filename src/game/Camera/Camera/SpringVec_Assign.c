#include <nitro/types.h>

typedef struct { s32 w[6]; } Blk_020118b4;

#pragma thumb on
void SpringVec_Assign(Blk_020118b4 *d, const Blk_020118b4 *s)
{
    d->w[0] = s->w[0];
    d->w[1] = s->w[1];
    d->w[2] = s->w[2];
    d->w[3] = s->w[3];
    d->w[4] = s->w[4];
    d->w[5] = s->w[5];
}
#pragma thumb reset
