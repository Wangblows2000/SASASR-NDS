#include <nitro/types.h>

typedef struct {
    u8 pad0[8];
    char name[12];
} UnkEnt_02050cb8;

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_02050cb8;

extern u8 *gGameData;
extern char data_021087f4[];
void *VMRefString_Create(const char *);
void ScriptVariant_SetRefString(void *, void *);

#pragma thumb on
void ScriptNet_GetFriendName(void *unused, UnkReq_02050cb8 *o)
{
    UnkEnt_02050cb8 *e = (UnkEnt_02050cb8 *)(gGameData + 0x5cc) + o->fc[0];
    if (e != 0)
        ScriptVariant_SetRefString(o->f14, VMRefString_Create(e->name));
    else
        ScriptVariant_SetRefString(o->f14, VMRefString_Create(data_021087f4));
}
#pragma thumb reset
