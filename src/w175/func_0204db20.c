#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *args;
} UnkStruct_0204db20;

extern u8 *data_02114d7c;

#pragma thumb on
void func_0204db20(void *self, UnkStruct_0204db20 *c)
{
    data_02114d7c[0x20] = c->args[0] != 0;
}
#pragma thumb reset
