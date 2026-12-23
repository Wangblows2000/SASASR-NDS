#include <nitro/types.h>

typedef struct {
    s8 name[0x18];
} UnkEnt_02052588;

typedef struct {
    u8 pad0[0x10];
    UnkEnt_02052588 ents[1];
} UnkG_02052588;

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
} UnkReq_02052588;

extern u8 *gGameData;
extern void *data_027e018c;
void *NetManager_GetSession(void *);
void NetSession_SetLocalNameFromChars(void *, UnkEnt_02052588 *);

#pragma thumb on
void Script_SetLicenseName(void *unused, UnkReq_02052588 *o)
{
    s8 *src;
    u8 i;
    UnkEnt_02052588 *e;
    src = (s8 *)o->fc[0];
    e = &((UnkG_02052588 *)gGameData)->ents[gGameData[0x1484]];
    if (src != 0) {
        for (i = 0; i < 10; i++)
            e->name[i] = src[i];
        NetSession_SetLocalNameFromChars(NetManager_GetSession(data_027e018c), &((UnkG_02052588 *)gGameData)->ents[gGameData[0x1484]]);
    }
}
#pragma thumb reset
