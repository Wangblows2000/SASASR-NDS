#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 key;
    u32 val;
} UnkEnt_02042734;

typedef struct {
    u8 pad[0x110];
    UnkEnt_02042734 tab[4];
} UnkStruct_02042734;

void NetSession_ReplacePlayerDataCallback(UnkStruct_02042734 *o, u32 key, u32 nkey, u32 val)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        u32 k = o->tab[i].key;
        if (k == key) {
            o->tab[i].key = nkey;
            o->tab[i].val = val;
        }
    }
}

#pragma thumb reset
