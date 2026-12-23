#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *args;
} UnkStruct_0204db20;

extern u8 *gRaceResults;

#pragma thumb on
void ScriptRace_SetWinsEnabled(void *self, UnkStruct_0204db20 *c)
{
    gRaceResults[0x20] = c->args[0] != 0;
}
#pragma thumb reset
