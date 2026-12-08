#include <nitro/types.h>
#include "w13/rand.h"

typedef struct {
    u8 pad0[0x24];
    void *f24;
} UnkStruct_02028528_obj;

typedef struct {
    u8 pad0[0x120];
    u8 f120;
    u8 pad121[0x8e8 - 0x121];
    s32 f8e8;
    u8 pad8ec[0x8f0 - 0x8ec];
    s32 f8f0;
    u8 pad8f4[0xa80 - 0x8f4];
    UnkRand_w13 rand;
} UnkStruct_02028528;

extern u8 *data_027e006c;

void func_02037388(void);

#pragma thumb on
void func_02028528(UnkStruct_02028528 *self)
{
    BOOL a, b;

    if ((*(UnkStruct_02028528_obj **)(data_027e006c + 0x48))->f24 == self)
        func_02037388();
    if (self->f120 == 0)
        return;
    switch (Rand32_w13(&self->rand, 4)) {
    case 0:
        a = TRUE;
        b = FALSE;
        break;
    case 1:
        a = FALSE;
        b = TRUE;
        break;
    default:
        a = TRUE;
        b = TRUE;
        break;
    }
    if (b)
    {
        if (Rand32_w13(&self->rand, 2) == 0)
            self->f8e8 = -0x1f;
        else
            self->f8e8 = 0x1f;
    }
    if (a)
    {
        if (Rand32_w13(&self->rand, 2) == 0)
            self->f8f0 = -0x1f;
        else
            self->f8f0 = 0x1f;
    }
}
#pragma thumb reset
