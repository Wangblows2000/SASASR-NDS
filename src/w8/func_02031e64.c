#include <nitro/types.h>

typedef struct {
    u8 pad0[0x834];
    s32 f834;
} UnkRacer_02031e64;

typedef struct {
    u8 pad0[0x774];
    s32 f774;
} UnkStruct_02031e64;

extern UnkRacer_02031e64 *data_027e0074[];

#pragma thumb on
UnkRacer_02031e64 *func_02031e64(UnkStruct_02031e64 *o)
{
    s32 i;
    for (i = 0; i < o->f774; i++) {
        if (data_027e0074[i]->f834 == 0) {
            return data_027e0074[i];
        }
    }
    return data_027e0074[0];
}
#pragma thumb reset
