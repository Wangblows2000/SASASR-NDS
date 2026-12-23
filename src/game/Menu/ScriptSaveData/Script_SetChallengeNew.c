#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *args;
} UnkStruct_02052b4c;

void SaveData_SetChallengeNew(s32 id, BOOL v);

#pragma thumb on
void Script_SetChallengeNew(void *self, UnkStruct_02052b4c *c)
{
    BOOL v = c->args[1] != 0;
    SaveData_SetChallengeNew((*(s32 **)((u8 *)c + 0xc))[0], v);
}
#pragma thumb reset
