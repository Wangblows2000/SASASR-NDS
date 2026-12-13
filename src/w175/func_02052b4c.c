#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *args;
} UnkStruct_02052b4c;

void func_0201300c(s32 id, BOOL v);

#pragma thumb on
void func_02052b4c(void *self, UnkStruct_02052b4c *c)
{
    BOOL v = c->args[1] != 0;
    func_0201300c((*(s32 **)((u8 *)c + 0xc))[0], v);
}
#pragma thumb reset
