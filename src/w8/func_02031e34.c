#include <nitro/types.h>

typedef struct {
    u8 pad0[0xba0];
    s32 fba0;
} UnkRacer_02031e34;

typedef struct {
    u8 pad0[0x774];
    s32 f774;
} UnkStruct_02031e34;

extern UnkRacer_02031e34 *data_027e0074[];

#pragma thumb on
UnkRacer_02031e34 *func_02031e34(UnkStruct_02031e34 *o, s32 id)
{
    s32 i;
    for (i = 0; i < o->f774; i++) {
        if (id == data_027e0074[i]->fba0) {
            return data_027e0074[i];
        }
    }
    return NULL;
}
#pragma thumb reset
