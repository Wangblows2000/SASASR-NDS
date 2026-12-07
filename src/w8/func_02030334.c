#include <nitro/types.h>

typedef struct {
    u8 pad0[0xacc];
    u8 facc;
} UnkRacer_02030334;

typedef struct {
    u8 pad0[0x774];
    s32 f774;
} UnkStruct_02030334;

extern UnkRacer_02030334 *data_027e0074[];

#pragma thumb on
s32 func_02030334(UnkStruct_02030334 *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < o->f774; i++) {
        if (data_027e0074[i]->facc == 0) {
            n++;
        }
    }
    return n;
}
#pragma thumb reset
