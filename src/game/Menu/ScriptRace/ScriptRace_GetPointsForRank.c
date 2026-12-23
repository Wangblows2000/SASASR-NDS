#include <nitro/types.h>

typedef struct {
    u32 x;
    u32 y;
} UnkPair_0204d98c;

typedef struct {
    u8 pad0[0xc];
    UnkPair_0204d98c *args;
    u8 pad10[4];
    u8 out[1];
} UnkStruct_0204d98c;

u32 RaceResults_GetPointsForRank(u32 a, u32 b);
void ScriptVariant_SetUlong(void *p, u32 v);

#pragma thumb on
void ScriptRace_GetPointsForRank(void *self, UnkStruct_0204d98c *c)
{
    ScriptVariant_SetUlong(c->out, RaceResults_GetPointsForRank(c->args->x, c->args->y));
}
#pragma thumb reset
